#include <iostream>

#include "hello_cryption.h"

int main() {
  if (!TestGenerateKey()) {
    std::cerr << "Generate rsa key failed";
    return 0;
  }

  std::string plain = "hello openssl";

  std::cout << "plain: " << plain;

  std::cout << "\n";
  std::cout << "**********";
  std::cout << "\n";
  std::cout << "**********";
  std::cout << "\n";

  std::string tmp_file_path = R"(tmp_crypt.dat)";
  TestFileEncrypt(plain, tmp_file_path);
  plain = "";
  plain = TestFileDecrypt(tmp_file_path);
  std::cout << "plain: " << plain;

  return 0;
}
