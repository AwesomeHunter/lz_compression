#pragma once

#include "suffix_array.hpp"

#include <algorithm>
#include <numeric>
#include <stdexcept>
#include <tuple>
#include <vector>

template <typename T>
struct LZ {
  using block_t = std::tuple<int, int, T>;

  template <typename InputIterator, typename OutputIterator>
  void decompress(InputIterator first, InputIterator last,
                  OutputIterator output) {
    std::vector<T> res;
    for (auto it = first; it != last; ++it) {
      auto [from, len, val] = *it;

      if (from < 0 || len < 0)
        throw std::runtime_error("invalid LZ block");

      for (int i = 0; i < len; ++i)
        res.emplace_back(res[from + i]);
      res.emplace_back(val);
    }

    std::copy(res.begin(), res.end(), output);
  }

  template <typename InputIterator, typename OutputIterator>
  void compress(InputIterator first, InputIterator last, OutputIterator output,
                int K) {
    std::vector inp(first, last);
    int n = ssize(inp);

    if (n == 0)
      return;

    SufArr sa(inp, K);
    auto lcp = get_lcp(inp, sa);

    std::vector<int> nxt(n, -1), prv(n, -1);
    std::iota(nxt.begin(), nxt.end() - 1, 1);
    std::iota(prv.begin() + 1, prv.end(), 0);

    std::vector<int> rev(n);
    for (int i = 0; i < n; ++i)
      rev[sa[i]] = i;

    std::vector<std::pair<int, int>> lpf(n);
    for (int i = n - 1; i > 0; --i) {
      int prv_idx = prv[rev[i]], cur_idx = rev[i], nxt_idx = nxt[rev[i]];
      if (prv_idx == -1)
        lpf[i] = {sa[nxt_idx], lcp[cur_idx]};
      else if (lcp[prv_idx] >= lcp[cur_idx])
        lpf[i] = {sa[prv_idx], lcp[prv_idx]};
      else
        lpf[i] = {sa[nxt_idx], lcp[cur_idx]};

      if (nxt_idx != -1)
        prv[nxt_idx] = prv_idx;
      if (prv_idx != -1) {
        lcp[prv_idx] = std::min(lcp[prv_idx], lcp[cur_idx]);
        nxt[prv_idx] = nxt_idx;
      }
    }

    for (int cur_pos = 0; cur_pos < n;) {
      auto [from, len] = lpf[cur_pos];
      if (cur_pos + len == n)
        *output++ = {from, len - 1, inp.back()};
      else if (cur_pos + len < n)
        *output++ = {from, len, inp[cur_pos + len]};
      else
        throw std::runtime_error("invalid LPF length");

      cur_pos += len + 1;
    }
  }
};
