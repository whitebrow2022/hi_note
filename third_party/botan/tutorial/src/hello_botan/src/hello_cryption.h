#pragma once

#include <cstdint>
#include <string>
#include <vector>

bool TestGenerateKey();

bool TestFileDecrypt(std::vector<uint8_t>& content, const std::string& file_path_str);
std::string TestFileDecrypt(const std::string& file_path_str);

bool TestFileEncrypt(const std::vector<uint8_t>& content, const std::string& file_path_str);
void TestFileEncrypt(const std::string& content, const std::string& file_path_str);
