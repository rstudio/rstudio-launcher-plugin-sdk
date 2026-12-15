RStudio Launcher Plugin Software Development Kit 1.1.5
--------------------------------------------------------------------------------------------

This is a security maintenance release. It makes no changes to the SDK's public API.

### New
* Updated the required version of Boost to 1.91.0.

* The minimum supported version of gcc/g++ is now 7.5.

* `dependencies/install-rsandbox.sh` installs a newer `rsandbox` build and now takes `jammy`, `noble`, `rhel8` or `rhel9` (`rhel8` on amd64 only) in place of `centos8` or `debian9`.

* The base64 and AES helpers in `system/Crypto.hpp` validate their inputs: a key or initialization vector that is too short and empty data to decrypt return an error, empty base64 input is handled, and the base64 encoding buffer is sized for padded output.

* `FilePath::openForRead`, `openForWrite` and `testWritePermissions` hold the file stream in a `std::unique_ptr`, which removes a possible double delete if an error was raised while handling a failed open.

* The documentation tooling installers use distribution packages: `dependencies/install-doxygen.sh` installs Doxygen from the distribution instead of building it from source, and `dependencies/install-bookdown.sh` installs Pandoc and R from the distribution, and bookdown from the distribution on apt-based systems when it installs R (otherwise from CRAN). The packaging image is based on Ubuntu 24.04 (Noble).

* Newlines in log message properties are replaced, so a property value cannot forge extra log lines.

* The SDK, sample plugins, and smoke test tool are now built with hardening flags by default: position-independent executables (PIE), `-fstack-protector-strong`, full RELRO with immediate binding (`-Wl,-z,relro,-z,now`), and `-D_FORTIFY_SOURCE=2` in release builds. Plugins built with the SDK's CMake project inherit these flags.


RStudio Launcher Plugin Software Development Kit 1.1.4
--------------------------------------------------------------------------------------------

### New
* Additional check to see if job is still running before pruning. (#76)

* Log errors when tailing job output, instead of reporting the error, to avoid  closing the stream. (#79)
  

RStudio Launcher Plugin Software Development Kit 1.1.3
--------------------------------------------------------------------------------------------

### New
* The main `syslog` log destination for plugins has been changed to a `file` log destination, causing logs to be written to file now by default. Logs are written to the `logging-dir` directory. By default, this is located at `/var/log/rstudio/launcher`.
  
* The `logging-dir` flag passed by the Launcher is now supported and determines where the main file log destination is created. By default, this is located at `/var/log/rstudio/launcher`.
