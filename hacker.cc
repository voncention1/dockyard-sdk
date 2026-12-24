#include <algorithm>
#include <bit>
#include <charconv>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <random>
#include <span>
#include <thread>

using namespace std::chrono_literals;

std::string bytes_to_hex(std::span<const std::byte> data,
                         bool uppercase = false) {
  const char *digits = uppercase ? "0123456789ABCDEF" : "0123456789abcdef";
  std::string out(data.size() * 2, '\0');

  for (size_t i = 0; i < data.size(); ++i) {
    const auto v = std::to_integer<uint8_t>(data[i]);
    out[i * 2] = digits[(v >> 4) & 0x0F];
    out[i * 2 + 1] = digits[v & 0x0F];
  }
  return out;
}

std::vector<std::byte> random_bytes(std::size_t size = 200) {
  std::random_device rd;
  using result_type = std::random_device::result_type;

  constexpr std::size_t chunk_size = sizeof(result_type);

  std::vector<std::byte> buffer(size);

  for (std::size_t i = 0; i < size;) {
    const result_type val = rd();
    const auto bytes = std::bit_cast<std::array<std::byte, chunk_size>>(val);

    const std::size_t to_copy = std::min(size - i, chunk_size);

    std::memcpy(buffer.data() + i, bytes.data(), to_copy);
    i += to_copy;
  }

  return buffer;
}

int main(int argc, const char **argv) {
  int64_t how_much = 100;
  if (argc > 1) {
    [[maybe_unused]] auto [ptr, ec] =
        std::from_chars(argv[1], argv[1] + std::strlen(argv[1]), how_much);
  }

  bool has_succeed = false;

  for (size_t i = 0; i <= 100;) {
    if (i % 10 == 0)
      i += 10;
    else
      i += 5;

    if (i % 50 == 0 && !has_succeed) {
      has_succeed = true;
      i = 15;
    }
    std::cout << "Hacking NASA mainframe... " << i << "%\n";
    std::this_thread::sleep_for(150ms);
  }
  std::cout << "Unlocking...\n";
  std::this_thread::sleep_for(2s);
  size_t total_sizes = 0;

  for (int64_t i = 0; i < std::abs(how_much); ++i) {
    std::vector<std::byte> garbage = random_bytes((i + 1) * 100);
    std::cout << bytes_to_hex(garbage);
    total_sizes += garbage.size();
    std::this_thread::sleep_for(100ms);
  }
  std::cout << std::endl;
  std::cout << "Completed.\n";
  std::this_thread::sleep_for(2s);
  std::cout << "Installing malware...\n";
  std::this_thread::sleep_for(15s);
  std::cout << "Installed malware. (" << total_sizes << " bytes.)\n\n";
  std::this_thread::sleep_for(2s);
  std::cout << "Infiltrating database...\n";
  std::this_thread::sleep_for(10s);
  std::cout << "Finished.\n\nWelcome, agent.\n";

  return 0;
}