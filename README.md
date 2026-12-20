# NAIT Round 1988

第 1988 届 NAIT Round（Nait isn't An Informatic Test）题目、标准程序、对拍暴力与数据生成器。

## 题目与文件

| 题目 | 中文名 | 标准程序 | 对拍暴力 | 数据生成器 |
| --- | --- | --- | --- | --- |
| blue | 蓝图 | `blue.cpp` | `blue_f.cpp` | `blue_m.cpp` |
| good | 优秀 | `good.cpp` | `good_f.cpp` | `good_m.cpp` |
| burger | 汉堡 | `burger.cpp` | `burger_f.cpp` | `burger_m.cpp` |
| atri | A.T.R.I. | `atri.cpp` | `atri_f.cpp` | `atri_m.cpp`、`atri_m_small.cpp` |

- `*_m.cpp` 为数据生成器，默认输出到标准输出；`atri_m_small.cpp` 用于生成小规模对拍数据。
- `*_f.cpp` 为小数据对拍用暴力程序。
- 非考察用的实验性实现（如 `atri_qa.cpp`、`atri_seg.cpp`、`atri_user.cpp`、`good2.cpp`、`good_old.cpp`）未纳入仓库。

## 题面与题解

- 题面：[Markdown](<记录/退役/NAIT Round 1988.md>) / [PDF](<NAIT Round 1988.pdf>)
- 题解：[Markdown](<记录/退役/NAIT Round 1988 题解.md>) / [PDF](<NAIT Round 1988 题解.pdf>)

## 编译与生成数据

```bash
g++ -std=c++17 -O2 -o blue blue.cpp
g++ -std=c++17 -O2 -o blue_m blue_m.cpp
./blue_m > 1.in
./blue < 1.in > 1.out
```

## 数据说明

本仓库不包含测试数据、选手提交源码及评测结果，仅保留数据生成器源码。

## License

GPL-3.0-only，详见 [LICENSE](LICENSE)。
