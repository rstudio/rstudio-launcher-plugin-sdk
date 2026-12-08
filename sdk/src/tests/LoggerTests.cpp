/*
 * LoggerTests.cpp
 *
 * Copyright (C) 2026 by Posit Software, PBC
 *
 * Unless you have received this program directly from RStudio pursuant to the terms of a commercial license agreement
 * with RStudio, then this program is licensed to you under the following terms:
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated
 * documentation files (the "Software"), to deal in the Software without restriction, including without limitation the
 * rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to
 * permit persons to whom the Software is furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all copies or substantial portions of the
 * Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE
 * WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
 * COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
 * OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
 *
 */

#include "TestMain.hpp"

#include <algorithm>
#include <string>

#include <Error.hpp>
#include <Optional.hpp>
#include <logging/Logger.hpp>

#include "MockLogDestination.hpp"

namespace rstudio {
namespace launcher_plugins {
namespace logging {

TEST_CASE("Log message properties stay on one line")
{
   MockLogPtr logDest = getMockLogDest();

   LogMessageProperties properties;
   properties.emplace_back("user", std::string("alice\n2026-01-01T00:00:00Z [test] ERROR forged entry"));
   properties.emplace_back("count", 3);

   logErrorMessage("Something failed", "", Optional<LogMessageProperties>(properties), ErrorLocation());

   REQUIRE(logDest->getSize() == 1);
   const std::string message = logDest->pop().Message;

   // The only newline is the one that terminates the entry.
   REQUIRE(!message.empty());
   CHECK(std::count(message.begin(), message.end(), '\n') == 1);
   CHECK(message.back() == '\n');

   CHECK(message.find("Something failed") != std::string::npos);
   CHECK(message.find("user: alice|||2026-01-01T00:00:00Z [test] ERROR forged entry") != std::string::npos);
   CHECK(message.find("count: 3") != std::string::npos);
}

} // namespace logging
} // namespace launcher_plugins
} // namespace rstudio
