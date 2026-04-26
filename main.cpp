#include "lz_comp.hpp"

#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>
#include <vector>

int main() {
  using LZ_t = LZ<std::uint8_t>;
  const int K = 255;

  std::ifstream inp("inp.txt", std::ios::binary);
  if (!inp) {
    std::cerr << "Failed to open inp.txt\n";
    return 1;
  }

  std::vector<std::uint8_t> input((std::istreambuf_iterator<char>(inp)),
                                  std::istreambuf_iterator<char>());

  LZ_t lz;
  std::vector<LZ_t::block_t> compressed;
  lz.compress(input.begin(), input.end(), std::back_inserter(compressed), K);

  std::vector<std::uint8_t> decompressed;
  lz.decompress(compressed.begin(), compressed.end(),
                std::back_inserter(decompressed));

  if (decompressed != input) {
    std::cerr << "Round-trip verification failed\n";
    return 1;
  }

  std::cout << "Round-trip verification passed\n";
  std::cout << "Input bytes: " << input.size() << "\n";
  std::cout << "LZ blocks: " << compressed.size() << "\n";

  std::ofstream out("out.txt");
  if (!out) {
    std::cerr << "Failed to open out.txt\n";
    return 1;
  }

  for (const auto &[from, len, val] : compressed)
    out << from << " " << len << " " << static_cast<int>(val) << "\n";

  return 0;
}
