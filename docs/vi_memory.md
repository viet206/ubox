# Bộ nhớ Ubox
Được rồi . Trang này chỉ đơn giản là một bảng tra cứu nhanh về cách sử dụng các hàm thao tác bộ nhớ trong Ubox đúng cách . Bởi Ubox có những thiết kế khá đặc biệt nên bạn cần phải biết một chút để sử dụng nó.
## Lý thuyết
Các hàm thao tác bộ nhớ trong Ubox thường có tiền tố `mem_` ( dành cho các hàm xử lý bộ nhớ chung như copy , làm sạch , ... ) và tiền tố `mm_` ( Viết tắt của `Memory Manament` . Nó là các hàm có liên quan đến cấp phát bộ nhớ ) . Điểm chung của các hàm thao tác bộ nhớ này là nó có yêu cầu khá đơn giản khi bạn chỉ cần có 1 vùng nhớ khả dụng , bất kể bạn sử dụng từ Heap , stack hay static buffer .
## Tra cứu hàm
### Mục lục
[mem_copy](#mem_copy)
[mem_clear](#mem_clear)
### mem_copy
Hàm copy vùng nhớ.
```c
int mem_copy(dst,src,size);
```
Giải thích:
- `dst` : Vùng nhớ muốn copy
- `src` : Vùng nhớ cần copy
- `size` : kích thước
Hàm sẽ trả về trạng thái Boolean
### mem_clear
Hàm làm sạch vùng nhớ . Nó giống như `memset` nhưng tiện lợi hơn một chút.
```c
int mem_clear(src,size);
```
Giải thích:
- `src` : Vùng nhớ cần làm sạch
- `size` : kích thước làm sạch
Hàm trả về giá trị Boolean
