/*
 * CryptoTests.cpp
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

#include <TestMain.hpp>

#include <string>
#include <vector>

#include <Error.hpp>
#include <system/Crypto.hpp>

namespace rstudio {
namespace launcher_plugins {
namespace system {
namespace crypto {

namespace {

const std::vector<unsigned char> s_key(16, 'k');
const std::vector<unsigned char> s_iv(16, 'i');
const std::vector<unsigned char> s_data = { 's', 'e', 'c', 'r', 'e', 't' };

} // anonymous namespace

TEST_CASE("Base64 with empty input")
{
   SECTION("Encode empty vector")
   {
      std::string encoded = "stale";
      REQUIRE_FALSE(base64Encode(std::vector<unsigned char>(), encoded));
      CHECK(encoded.empty());
   }

   SECTION("Encode zero length buffer")
   {
      std::string encoded = "stale";
      REQUIRE_FALSE(base64Encode(nullptr, 0, encoded));
      CHECK(encoded.empty());
   }

   SECTION("Decode empty string to vector")
   {
      std::vector<unsigned char> decoded = { 'x' };
      REQUIRE_FALSE(base64Decode("", decoded));
      CHECK(decoded.empty());
   }

   SECTION("Decode empty string to string")
   {
      std::string decoded;
      REQUIRE_FALSE(base64Decode("", decoded));
      CHECK(decoded.empty());
   }

   SECTION("Round trip still works")
   {
      std::string encoded;
      REQUIRE_FALSE(base64Encode(s_data, encoded));
      CHECK(encoded == "c2VjcmV0");

      std::vector<unsigned char> decoded;
      REQUIRE_FALSE(base64Decode(encoded, decoded));
      CHECK(decoded == s_data);
   }

   SECTION("Round trip of input which needs padding")
   {
      const std::vector<unsigned char> oneByte = { 'a' }, twoBytes = { 'a', 'b' };
      std::string encoded;
      std::vector<unsigned char> decoded;

      REQUIRE_FALSE(base64Encode(oneByte, encoded));
      CHECK(encoded == "YQ==");
      REQUIRE_FALSE(base64Decode(encoded, decoded));
      CHECK(decoded == oneByte);

      REQUIRE_FALSE(base64Encode(twoBytes, encoded));
      CHECK(encoded == "YWI=");
      REQUIRE_FALSE(base64Decode(encoded, decoded));
      CHECK(decoded == twoBytes);
   }
}

TEST_CASE("AES argument validation")
{
   std::vector<unsigned char> encrypted;
   REQUIRE_FALSE(aesEncrypt(s_data, s_key, s_iv, encrypted));

   SECTION("Round trip")
   {
      std::vector<unsigned char> decrypted;
      REQUIRE_FALSE(aesDecrypt(encrypted, s_key, s_iv, decrypted));
      CHECK(decrypted == s_data);
   }

   SECTION("Round trip without an IV")
   {
      std::vector<unsigned char> noIvEncrypted, decrypted;
      REQUIRE_FALSE(aesEncrypt(s_data, s_key, noIvEncrypted));
      REQUIRE_FALSE(aesDecrypt(noIvEncrypted, s_key, {}, decrypted));
      CHECK(decrypted == s_data);
   }

   SECTION("Encrypt empty data")
   {
      std::vector<unsigned char> emptyEncrypted, decrypted = { 'x' };
      REQUIRE_FALSE(aesEncrypt({}, s_key, s_iv, emptyEncrypted));
      CHECK(emptyEncrypted.size() == 16);
      REQUIRE_FALSE(aesDecrypt(emptyEncrypted, s_key, s_iv, decrypted));
      CHECK(decrypted.empty());
   }

   SECTION("Short key")
   {
      const std::vector<unsigned char> shortKey(15, 'k');
      std::vector<unsigned char> out;
      CHECK(aesEncrypt(s_data, shortKey, s_iv, out));
      CHECK(aesEncrypt(s_data, {}, s_iv, out));
      CHECK(aesDecrypt(encrypted, shortKey, s_iv, out));
      CHECK(aesDecrypt(encrypted, {}, s_iv, out));
   }

   SECTION("Short IV")
   {
      const std::vector<unsigned char> shortIv(15, 'i');
      std::vector<unsigned char> out;
      CHECK(aesEncrypt(s_data, s_key, shortIv, out));
      CHECK(aesDecrypt(encrypted, s_key, shortIv, out));
   }

   SECTION("Empty ciphertext")
   {
      std::vector<unsigned char> out;
      CHECK(aesDecrypt({}, s_key, s_iv, out));
   }

   SECTION("Truncated ciphertext")
   {
      std::vector<unsigned char> out;
      encrypted.pop_back();
      CHECK(aesDecrypt(encrypted, s_key, s_iv, out));
   }
}

TEST_CASE("Decrypt and base64 decode with bad input")
{
   const std::string key(16, 'k');
   std::string iv, encrypted;
   REQUIRE_FALSE(encryptAndBase64Encode("secret", key, iv, encrypted));

   SECTION("Round trip")
   {
      std::string decrypted;
      REQUIRE_FALSE(decryptAndBase64Decode(encrypted, key, iv, decrypted));
      CHECK(decrypted == "secret");
   }

   SECTION("Empty input")
   {
      std::string decrypted;
      CHECK(decryptAndBase64Decode("", key, iv, decrypted));
   }

   SECTION("IV which decodes to fewer bytes than a block")
   {
      // 8 base64 characters decode to 6 bytes.
      std::string decrypted;
      CHECK(decryptAndBase64Decode(encrypted, key, "aXZpdml2", decrypted));
   }

   SECTION("Short key")
   {
      std::string decrypted;
      CHECK(decryptAndBase64Decode(encrypted, "short", iv, decrypted));
   }
}

} // namespace crypto
} // namespace system
} // namespace launcher_plugins
} // namespace rstudio
