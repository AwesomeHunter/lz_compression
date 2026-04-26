#pragma once

#include <span>
#include <tuple>
#include <vector>

struct SufArr {
  // http://www.cs.cmu.edu/~guyb/paralg/papers/KarkkainenSanders03.pdf (Juha
  // Karkkainen and Peter Sanders)

  std::vector<int> _sa;

  SufArr(auto inp, int _K) {
    int n = ssize(inp);
    _sa.resize(n);

    if (n == 0)
      return;

    if (n == 1) {
      _sa[0] = 0;
      return;
    }

    inp.insert(inp.end(), 3, 0);
    build(inp, _sa, n, _K);
  }

  auto operator[](int i) const {
    return _sa[i];
  }

  void radix_pass(const auto &a, auto &b, const auto &r, int n, int K) {
    std::vector<int> c(K + 1);

    for (int i = 0; i < n; ++i)
      ++c[r[a[i]]];

    for (int i = 0, sum = 0; i <= K; ++i) {
      int t = c[i];
      c[i] = sum;
      sum += t;
    }

    for (int i = 0; i < n; ++i)
      b[c[r[a[i]]]++] = a[i];
  }

  void build(const auto &s, auto &SA, int n, int K) {
    int n0 = (n + 2) / 3, n1 = (n + 1) / 3, n2 = n / 3, n02 = n0 + n2;

    std::vector<int> s12(n02 + 3);
    std::vector<int> SA12(n02 + 3);
    std::vector<int> s0(n0);
    std::vector<int> SA0(n0);

    for (int i = 0, j = 0; i < n + (n0 - n1); ++i) {
      if (i % 3 != 0)
        s12[j++] = i;
    }

    radix_pass(s12, SA12, std::span(s.begin() + 2, s.end()), n02, K);
    radix_pass(SA12, s12, std::span(s.begin() + 1, s.end()), n02, K);
    radix_pass(s12, SA12, std::span(s.begin() + 0, s.end()), n02, K);

    int name = 0, c0 = -1, c1 = -1, c2 = -1;
    for (int i = 0; i < n02; ++i) {
      if (s[SA12[i]] != c0 or s[SA12[i] + 1] != c1 or s[SA12[i] + 2] != c2) {
        ++name;
        c0 = s[SA12[i]];
        c1 = s[SA12[i] + 1];
        c2 = s[SA12[i] + 2];
      }
      if (SA12[i] % 3 == 1)
        s12[SA12[i] / 3] = name;
      else
        s12[SA12[i] / 3 + n0] = name;
    }

    if (name < n02) {
      build(s12, SA12, n02, name);
      for (int i = 0; i < n02; ++i)
        s12[SA12[i]] = i + 1;
    } else {
      for (int i = 0; i < n02; ++i)
        SA12[s12[i] - 1] = i;
    }

    for (int i = 0, j = 0; i < n02; ++i) {
      if (SA12[i] < n0)
        s0[j++] = 3 * SA12[i];
    }

    radix_pass(s0, SA0, std::span(s.begin(), s.end()), n0, K);

    for (int p = 0, t = n0 - n1, k = 0; k < n; ++k) {
      int i = (SA12[t] < n0 ? SA12[t] * 3 + 1 : (SA12[t] - n0) * 3 + 2);
      int j = SA0[p];

      if (SA12[t] < n0
              ? (std::tie(s[i], s12[SA12[t] + n0]) < std::tie(s[j], s12[j / 3]))
              : (std::tie(s[i], s[i + 1], s12[SA12[t] - n0 + 1]) <
                 std::tie(s[j], s[j + 1], s12[j / 3 + n0]))) {
        SA[k] = i;
        t++;
        if (t == n02) {
          for (k++; p < n0; ++p, ++k)
            SA[k] = SA0[p];
        }
      } else {
        SA[k] = j;
        p++;
        if (p == n0) {
          for (k++; t < n02; ++t, ++k)
            SA[k] = (SA12[t] < n0 ? SA12[t] * 3 + 1 : (SA12[t] - n0) * 3 + 2);
        }
      }
    }
  }
};

auto get_lcp(const auto &inp, const auto &sa) {
  // https://codeforces.com/blog/entry/12796 (adamant)

  int n = ssize(inp), k = 0;
  std::vector<int> lcp(n);
  std::vector<int> rank(n);

  for (int i = 0; i < n; ++i)
    rank[sa[i]] = i;

  for (int i = 0; i < n; i++, k ? k-- : 0) {
    if (rank[i] == n - 1) {
      k = 0;
      continue;
    }
    int j = sa[rank[i] + 1];
    while (i + k < n and j + k < n and inp[i + k] == inp[j + k])
      ++k;
    lcp[rank[i]] = k;
  }

  return lcp;
}
