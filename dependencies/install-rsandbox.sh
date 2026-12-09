#!/usr/bin/env bash

#
# install-rsandbox.sh
#
# Copyright (C) 2020 by RStudio, PBC
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in all
# copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
# SOFTWARE.
#

# Exit on failed commands
set -e

# Make sure we're in the directory of this script
cd "$(readlink -f "$(dirname "${BASH_SOURCE[0]}")")"

# Source common functions.
. ./base-script.sh

OS_NAME="$1"

# Each supported OS uses the build from the folder with a compatible set of system libraries.
case "$OS_NAME" in
  jammy|noble) OS_FOLDER="jammy" ;;
  rhel8)       OS_FOLDER="rhel8" ;;
  rhel9)       OS_FOLDER="fedora36" ;;
  *)
    echo "Usage: ./install-rsandbox.sh <os name>"
    echo "Valid os names:"
    echo "  jammy"
    echo "  noble"
    echo "  rhel8"
    echo "  rhel9"
    exit 1
    ;;
esac

case "$(uname -m)" in
  x86_64)  ARCH="amd64" ;;
  aarch64) ARCH="arm64" ;;
  *)
    echo "Unsupported architecture: $(uname -m)" >&2
    exit 1
    ;;
esac

if [[ "$OS_NAME" == "rhel8" && "$ARCH" == "arm64" ]]; then
  echo "There is no arm64 build of rsandbox for rhel8." >&2
  exit 1
fi

if [[ $(haveCommand "yum") -eq 1 ]]; then
  sudo yum update -y
  sudo yum install -y wget sudo
else
  sudo apt update
  sudo apt install -y wget sudo
fi

DOWNLOAD_DIR="$(makeTmpDir rsandbox-dl)"
RSP_VERSION="2025.04.0-daily-376.pro1"
TAR_DIR="rsp-monitor-rstudio-pm-$ARCH-$RSP_VERSION"

TAR_FILE="$TAR_DIR.tar.gz"
wget "https://s3.amazonaws.com/rstudio-ide-build/monitor/$OS_FOLDER/$TAR_FILE" -O "${DOWNLOAD_DIR}/${TAR_FILE}"

tar -xzf "${DOWNLOAD_DIR}/${TAR_FILE}" -C "${DOWNLOAD_DIR}/"
INSTALL_DIR=/opt/tools/rstudio-launcher-plugin-sdk/bin
sudo mkdir -p "$INSTALL_DIR"
sudo cp "${DOWNLOAD_DIR}/${TAR_DIR}/rsandbox" "$INSTALL_DIR"

rm -rf temp
