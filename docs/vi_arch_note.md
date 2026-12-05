# Kiến trúc Ubox
Đây là tài liệu về kiến trúc của Ubox . Nó lý giải các quyết định kiến trúc của Ubox , bao gồm các kỹ thuật ( như thuật toán R21 , allocators , ... ) và các quy ước ( như mẫu hàm , quy ước đặt tên ) . Tài liệu này được soạn ra nhằm để hỗ trợ các nhà phát triển có thể nhanh chóng hiểu Ubox hơn , biết cách tận dụng và tích hợp , cũng như tránh khỏi một số thao tác gây UB.
## Quy ước hàm
Tuy là một Utils nhỏ gọn , nhưng Ubox vẫn có một quy ước hàm riêng , áp dụng cho tất cả các hàm trong dự án . Quy ước này được thiết kế để đi theo các tiêu chí chính:
- dễ nhớ
- rõ ràng
- tách biệt giữa Output và Errors  
Được rồi , ngay trong phần giới thiệu thì Ubox luôn đề cao sự đơn giản , dễ nhớ . Bạn có thể thấy rõ điều đó , từ cách cài đặt , sử dụng , cho đến phát triển . Các Hàm trong Ubox luôn được viết theo một khuôn mẫu:
```
bool func(dst,src,...)
```
Giải thích:
- `bool`: Mã Boolean trả về , ám chỉ trạng thái xử lý của hàm ( như thành công (1)  hoặc thất bại (0)  ). Lý do của việc trả về như thế này nhằm để thống nhất cách gỡ lỗi cho các hàm của Ubox , khi chỉ có 2 trạng thái giúp dễ kiểm soát Logic hơn , và giữ mọi thứ đơn giản vì tất cả hàm luôn luôn trả về 2 trạng thái . Và còn việc Ubox chọn False ( tức 0 ) và True ( tức 1 ) Là do chúng khớp với Boolean trong C . Do đó , bạn có thể kiểm tra hàm thực thi thành công hay không theo một cách viết gọn gàng hơn . Một lưu ý nữa thì đây là tham số bắt buộc đối với các hàm cần trả về một cái gì đó.
- `func`: Đây là tên hàm . Cái tên này được tạo ra dựa trên quy ước đặt tên
- `dst`: Tham số đầu tiên , luôn là một con trỏ ( nó có thể trỏ tới một biến , hoặc một con trỏ khác ). Nó đại diện cho đầu ra của hàm ( kết quả hàm trả về ) nhưng sẽ tùy thuộc vào trạng thái thực thi của hàm . Nếu hàm trả về True ,con trỏ sẽ bị ghi đến giải tham chiếu của nó ( đó cũng là lý do tham số này luôn là một con trỏ ) . Còn nếu hàm trả về False , con trỏ sẽ không bị ghi đè . Mọi thứ vẫn sẽ giữ nguyên. Khác với `dst` , tham số này có thể không cần thiết đối với một số hàm như `mem_clear` , vì nó chỉ trả về trạng thái Boolean , và một vùng nhớ cần được làm sạch ( đầu vào ).
- `src`: Tham số thứ hai , nó có thể là con trỏ hoặc là một biến . Đại diện cho dữ liệu hàm cần xử lý để tạo ra kết quả ( đầu vào ). Tham số này sẽ không bị thay đổi giá trị , ngay cả khi hàm trả về True / False như `dst`
- `...`: Từ tham số thứ ba trở đi là tham số của hàm . Nó cũng là dữ liệu hàm cần xử lý , Nhưng đừng nhầm lẫn với `src` . Vì đây là những đầu vào phụ , đóng vai trò làm rõ thông tin cho `src` . Ví dụ thực tế nhất để bạn có thể hiểu là nó trông như thế nào là hàm `mem_copy` . Nó nhận 3 tham số lần lượt là đầu ra , đầu vào , và độ dài . Thì khi đó , độ dài là tham số thứ 3 , ta hiểu nó là tùy chọn của `mem_copy` muốn chúng ta Copy bao nhiêu Byte từ vùng nhớ đầu vào sang vùng nhớ đầu ra.  
Một vài các ví dụ:
```c

// Checking
if ( ! str_equal("Hello","Hello",5)) {
	printf("two string is not equal\n");
	exit(1);
}

if ( ! mem_clear(buf,64)) {
	printf("Memory Clear Failed");
	exit(1);
}
```
## Quy ước đặt tên
Đã có bao giờ bạn cảm thấy bực tức , khó chịu khi gọi một hàm có cái tên khiến bạn gõ dài dòng đến mức mệt mỏi như `LinearAllocatorAlloc` hoặc một cái tên ngắn đến mức khó hiểu như `lnalloc` . Từ đó , quy ước đặt tên này được soạn ra nhằm để thống nhất cách tạo ra một cái tên sao cho đủ dài để hiểu nhưng cũng đủ ngắn để không bị mệt mỏi khi gõ phím . Một cái tên được đặt sẽ luôn theo một khuôn mẫu:
```
prefix_suffix_postfix
```
Ta có thể giải thích đơn giản:
- `prefix` : đọc là tiền tố , hoặc là miền . Nó được sử dụng chủ yếu trong việc tạo ra các không gian tên cho biến và hàm . Bạn sẽ thấy điều này rất rõ ràng trong tệp Header của Ubox , khi tiền tố của các hàm luôn bắt đầu bằng `mem_` ( dành cho thao tác bộ nhớ ) , `mm_` ( cho các trình cấp phát bộ nhớ ) , `str_` ( các hàm xử lý chuỗi ) , ...
- `suffix` : đọc là trung tố . Nó thường mang khá ít ý nghĩa , chỉ hữu ích khi đặt tên cho các hàm chuyển đổi dữ liệu như `str_to_int` , `int_to_str` chẳng hạn . Ubox hiện tại chỉ có mỗi trung tố `_to_`
- `postfix` : đọc là tiền tố . Nó mang nhiều ý nghĩa nhất , thường đại diện cho hành động để làm một việc gì đó . Và dữ liệu thao tác sẽ được đặt theo tiền tố . Một ví dụ về `mem_copy` , nó là hàm copy ( có hậu tố `_copy` ) và làm việc với bộ nhớ ( có tiền tố `_mem` ) . Bạn không nên nhầm lẫn nó với `str_copy` , mặc dù chúng đều có hậu tố giống nhau , nhưng tiền tố của nó lại khác nhau hoàn toàn.
Quy ước này cũng có một số ngoại lệ nhỏ về việc Nhiều cái tên có thể không cần `suffix` nếu chúng không phải là các hàm chuyển đổi:  
Ví dụ:
```
mem_copy
str_copy

int_to_str
str_to_int
```
