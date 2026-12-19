# C1M2 · GNU Make và GCC

Trên máy Windows đã cài MSYS2 UCRT64 và AMD Vitis 2026.1, nhấp đúp **SHOW_C1M2.cmd**. Đặt cửa sổ thư mục src và terminal cạnh nhau. Nhấn F5 trong thư mục nếu danh sách chưa cập nhật. Nhấn phím bất kỳ trong terminal sau mỗi bước.

1. **HOST** biên dịch main.c và memory.c. Chạy c1m2.exe để thấy `aXy72_L+R`. Byte thứ 7 là NUL nên không hiện ký tự.
2. **MSP432** biên dịch thêm startup, system và interrupts. Kiểm tra c1m2.out có định dạng elf32-littlearm cùng c1m2.map và c1m2.asm. PRINTF bị tắt trên MSP432. Bước này chỉ tạo firmware.
3. **Clean** xóa sản phẩm biên dịch. Trong src còn 5 tệp C, Makefile và sources.mk.

## Chạy thủ công trên Linux

Cần GNU Make, GCC, binutils và GNU Arm Embedded Toolchain. Chạy từ thư mục C1M2.

```sh
cd src
make clean
make build PLATFORM=HOST
./c1m2.out
ls
make clean
make build PLATFORM=MSP432
arm-none-eabi-objdump -f c1m2.out
ls
make clean
ls
```

Có thể dùng thêm `make main.i`, `make main.asm`, `make main.o` và `make compile-all`. Luôn chọn cùng PLATFORM cho các lệnh trong một lần build. Kích thước thay đổi theo hệ điều hành và bộ công cụ. Firmware dùng Reset_Handler và mã khởi động có sẵn, không cần thư viện C khi liên kết.

## Nguồn

Mã C, header và linker script từ [bài C1M2 trong repo của Renato Soriano](https://github.com/renatosoriano/Coursera_Introduction-to-Embedded-Systems-Software-and-Development-Environments/tree/fc5578f0b8ffce9e54329b4d9b0a0dfa1dd52c5a/Assignments/C1M2), giữ nguyên thông báo bản quyền của tác giả. Makefile và sources.mk được viết lại để hỗ trợ Windows và Linux.
