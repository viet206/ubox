# ubox
## Giới thiệu
Là từ viết tắt của `micro box` . Nó được viết ra Nhằm để hỗ trợ hiệu suất và giúp viết code đơn giản hơn . Tức nó sẽ giải quyết những vấn đề mà bản thân libc không thể giải quyết được ( như `strtok` an toàn , Overhead Allocator , ... ) Bằng các giải pháp thay thế tiết kiệm và bền bỉ hơn ( có Allocator , Formatting , các  API chuỗi riêng , ... ).
## Mục đích
Tôi nghĩ sẽ rất ít có lý do gì đó khiến bạn phải sử dụng ubox nếu libc đã đủ cho nhu cầu của bạn . Nhưng không phải như vậy mà ta nói ubox vô dụng . Nó rất hữu ích đối với một số bài toán hẹp:
- sử dụng trên MCU : Trên đó không có OS , `malloc` của newlib thì thường gây Fragment nặng nề , kèm theo Overhead khá lớn . Lúc này ubox sẽ phát huy tác dụng vì Allocator của nó được thiết kể để "quản lý bộ nhớ" , chứ không thật sự là "cấp phát" . Do đó , bạn chỉ cần 1 vùng Static Memory
- cần xử lý chuỗi an toàn :...
## Càt đặt & Sử dụng
Có thể nói thì việc cài đặt và sử dụng ubox thật sự rất đơn giản . Trong thư mục `test/`
```sh
$ make
```
Và khi biên dịch thì bạn chỉ cần
```sh
$ gcc -I. ubox.o test.c
```
## Đóng góp
Đây chỉ đơn giản là công cụ cá nhân . Tôi mong rằng bạn sẽ thấy nó hữu ích . Và bạn có thể đóng góp bất cứ ý tưởng gì nếu muốn
## Giấy phép
Dự án này được đăng ký theo giấy phép MIT . Vui lòng đọc [LICENSE](LICENSE) để biết thêm chi tiết.
