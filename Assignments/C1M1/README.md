# Assignment 1 · Thống kê mảng số nguyên không dấu

**Phan Trần Thanh Tùng** · Nhúng 2026.1

Chương trình C phân tích 40 phần tử kiểu `unsigned char`, in mảng ban đầu, sắp xếp giảm dần và in bốn thống kê. Giá trị trung bình và trung vị được làm tròn xuống.

## Kết quả chạy

```text
Assignment 1 | Phan Tran Thanh Tung | Nhung_2026.1
Original array (40 values)
 34 201 190 154   8 194   2   6
114  88  45  76 123  87  25  23
200 122 150  90  92  87 177 244
201   6  12  60   8   2   5  67
  7  87 250 230  99   3 100  90

Sorted array (largest to smallest)
250 244 230 201 201 200 194 190
177 154 150 123 122 114 100  99
 92  90  90  88  87  87  87  76
 67  60  45  34  25  23  12   8
  8   7   6   6   5   3   2   2

Statistics
Minimum = 2
Maximum = 250
Mean    = 93
Median  = 87
```

## Biên dịch và chạy

Trong thư mục `Assignments/C1M1`, dùng GCC trên Linux hoặc Git Bash:

```sh
gcc -std=c11 -Wall -Wextra -Werror -pedantic stats.c -o stats
./stats
```

Trên Windows PowerShell, dùng `-o stats.exe` rồi chạy `.\stats.exe`.

[Dữ liệu và yêu cầu C1M1](https://github.com/renatosoriano/Coursera_Introduction-to-Embedded-Systems-Software-and-Development-Environments/tree/master/Assignments/C1M1)
