# Ngonday — Thư mục làm bài tập lớn AC2050

Thư mục này chứa bản sao code và dữ liệu từ bộ sườn gốc để nhóm tự hoàn thiện bài tập lớn. Đề bài, phiếu nhiệm vụ theo nhóm và mẫu báo cáo nằm ở `../Giang-work/documents/`.

> Mã nhóm: **XX** (thay bằng mã nhóm được giao, ví dụ `09`)
> Hàm riêng của nhóm: **`teamXX`**

## Cấu trúc

- Các tệp `.c` và `.h` ở cấp thư mục này: mã nguồn chương trình C11 mô phỏng đăng ký lớp học.
- `data/`: dữ liệu CSV mẫu. Giữ nguyên khi nộp; chỉ sửa trên bản sao riêng khi cần thử đầu vào khác.

## Biên dịch và chạy

Mở terminal tại thư mục `Ngonday` (thư mục chứa `main.c`, giữ `data/` cùng cấp).

Windows, PowerShell có GCC:

```powershell
gcc -std=c11 -Wall -Wextra -pedantic (Get-ChildItem *.c).Name -o ac2050.exe
.\ac2050.exe common
.\ac2050.exe team XX normal
.\ac2050.exe team XX edge
```

Linux hoặc macOS:

```bash
gcc -std=c11 -Wall -Wextra -pedantic *.c -o ac2050
./ac2050 common
./ac2050 team XX normal
./ac2050 team XX edge
```

Thay `XX` bằng mã nhóm. Thông báo `CHUA LAM` nghĩa là chương trình vừa gọi đến một hàm còn trống cần nhóm tự cài đặt.

## Phạm vi được chỉnh sửa

Chỉ thay đổi thân của năm hàm được giao, giữ nguyên tên hàm, kiểu trả về và danh sách tham số:

- [ ] `append_queue_node` trong `ch05_stack_queue_assignment.c`
- [ ] `shift_element_right` trong `ch06_sorting_assignment.c`
- [ ] `narrow_search_range` trong `ch07_searching_assignment.c`
- [ ] `traverse_inorder` trong `ch08_trees_assignment.c`
- [ ] `teamXX` theo phiếu nhiệm vụ của nhóm

Giữ nguyên `main.c`, mọi tệp `.h`, mã hỗ trợ, dữ liệu mẫu trong `data/`, cách gọi lệnh, định dạng đầu ra và các hàm `teamXX` của nhóm khác. Không thêm hàm phụ, tệp mã nguồn hay khai báo mới ngoài năm thân hàm được giao.

## Checklist làm bài

- [ ] Đọc đề chung và phiếu nhiệm vụ của nhóm trong `../Giang-work/documents/`
- [ ] Chạy thử `common`, `team XX normal`, `team XX edge` trên bản sườn gốc và ghi lại kết quả ban đầu
- [ ] Phân công: mỗi thành viên ghi tên, hàm phụ trách và một tình huống sẽ kiểm tra
- [ ] Tự thiết kế và viết bốn hàm chung
- [ ] Tự thiết kế và viết hàm riêng `teamXX`
- [ ] Kiểm tra phần chung: nhận/chờ/hoàn tác, một lượt sắp xếp chèn, số lần so sánh khi tìm kiếm, hai cây và duyệt trung thứ tự
- [ ] Phân tích bốn tình huống của nhiệm vụ riêng theo bốn tiêu chí chấm; chạy một tình huống thường và một tình huống dễ sai, ghi dự đoán trước khi chạy rồi đối chiếu kết quả thực tế
- [ ] Ít nhất một bộ dữ liệu kiểm tra do nhóm tự chọn (thử trên bản sao riêng, quay lại dữ liệu gốc trước khi nộp)
- [ ] Viết báo cáo theo mẫu `team_report_template.docx`, lưu thành `teamXX_report.docx`
- [ ] Điền bảng phân công, minh chứng và khai báo sử dụng AI của từng thành viên
- [ ] Đối chiếu với bản sườn gốc: mọi thay đổi chỉ nằm trong thân năm hàm được giao, bỏ lệnh in tạm, dùng lại dữ liệu gốc
- [ ] Biên dịch và chạy lại `common` cùng `normal`/`edge` của nhóm trước khi đóng gói nộp

## Quy định sử dụng AI

Theo đề bài: được dùng AI để học khái niệm, cú pháp, ý nghĩa thông báo lỗi và nhận góp ý gỡ lỗi trên phương án hoặc mã nhóm đã tự viết. Không yêu cầu hoặc sử dụng lời giải, giả mã chi tiết hay bản vá do AI tạo cho năm hàm được giao. Nhóm tự chọn hai tình huống kiểm tra, tự ghi dự đoán, kết quả và lời giải thích. Khai báo việc sử dụng AI đúng quy định trong báo cáo không bị trừ điểm.
