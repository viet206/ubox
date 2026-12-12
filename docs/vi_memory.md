# Memory API
Đây là trang tra cứu nhanh các API liên quan đến bộ nhớ trong ubox
## Mục lục
- [mem_copy](#mem_copy)
- [mem_clear](#mem_clear)

## mem_copy
Hàm này copy dữ liệu từ vùng nhớ `dst` sang vùng nhớ `src` với kích thước `size` . Kết quả sẽ được trả về dạng Boolean
```c
int mem_copy(byte_t* dst,byte_t* src,uint_t size);
```
## mem_clear
Hàm này giống như `memset` , nhưng nó mặc định sẽ điền số 0 thay vì chọn một số gì đó ( bỏ tham số thứ 2 của `memset` )
```c
int mem_clear(byte_t* mem,uint_t size);
```
