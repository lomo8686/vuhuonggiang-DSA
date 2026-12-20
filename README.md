# AC2050 — Bài tập lớn: Đăng ký lớp học

Repo chứa bộ sườn bài tập lớn AC2050 và thư mục làm bài của nhóm. Mỗi nhóm hai
đến bốn sinh viên hoàn thiện một chương trình C11 mô phỏng đăng ký lớp học
trong bốn tuần; tuần thứ năm, nhóm chạy chương trình đã nộp và từng thành viên
giải thích kết quả khi giảng viên thay đổi đầu vào.

## Cấu trúc repo

| Thư mục | Nội dung |
|---|---|
| [`Giang-work/`](Giang-work/) | Toàn bộ 42 tệp gốc: 18 tệp code/header, `data/` gồm 6 CSV, `documents/` gồm đề bài, phiếu nhiệm vụ 15 nhóm, hướng dẫn cài GCC và mẫu báo cáo |
| [`Ngonday/`](Ngonday/) | Thư mục làm bài của nhóm: bản sao code và dữ liệu từ sườn gốc, kèm [README chi tiết](Ngonday/README.md) gồm tóm tắt đề bài, lệnh biên dịch/chạy và checklist |

Đề bài đầy đủ: [`Giang-work/documents/ac2050_assignment.pdf`](Giang-work/documents/ac2050_assignment.pdf).
Phiếu nhiệm vụ riêng của từng nhóm: `Giang-work/documents/team01.pdf` đến
`team15.pdf`. Mẫu báo cáo: `Giang-work/documents/team_report_template.docx`.

## Bài toán

Một sinh viên xin đăng ký lớp. Nếu lớp còn chỗ, sinh viên được thêm vào danh
sách đã đăng ký; nếu lớp đã đủ sĩ số, sinh viên vào cuối hàng chờ. Khi một
người trong lớp hủy đăng ký, người đứng đầu hàng chờ được cấp chỗ. Nếu hoàn
tác ngay sau đó, người vừa hủy trở lại danh sách lớp và người vừa được cấp chỗ
trở về đầu hàng chờ. Sĩ số có thể không đổi trong quá trình này dù thành phần
lớp đã thay đổi.

Một học phần có thể mở nhiều lớp. Mỗi lớp được nhận diện bằng bốn trường: mã
học phần, mã lớp, học kỳ và năm. Mã học phần và mã sinh viên đều lưu dưới dạng
chuỗi.

## Việc mỗi nhóm phải làm

Mọi nhóm cùng hoàn thiện bốn hàm chung và một hàm riêng theo mã nhóm. Chỉ được
thay đổi thân của năm hàm này, giữ nguyên tên hàm, kiểu trả về và danh sách
tham số:

| Hàm | Tệp | Nội dung |
|---|---|---|
| `append_queue_node` | `ch05_stack_queue_assignment.c` | Nối nút vào cuối hàng chờ, cập nhật con trỏ đầu, con trỏ đuôi và số người chờ |
| `shift_element_right` | `ch06_sorting_assignment.c` | Dịch một phần tử trong một lượt sắp xếp chèn |
| `narrow_search_range` | `ch07_searching_assignment.c` | Cập nhật biên khi tìm kiếm nhị phân |
| `traverse_inorder` | `ch08_trees_assignment.c` | Ghi các mã học phần theo thứ tự trung tự của cây |
| `teamXX` | Theo phiếu nhóm | Nhiệm vụ riêng của nhóm, chấm theo bốn tiêu chí |

Giữ nguyên `main.c`, mọi tệp `.h`, mã hỗ trợ, dữ liệu mẫu, cách gọi lệnh và
định dạng đầu ra. Không thêm hàm phụ, tệp mã nguồn hay khai báo mới ngoài năm
thân hàm được giao, và giữ nguyên các hàm của nhóm khác trong cùng tệp.

Chi tiết nhiệm vụ riêng của 15 nhóm, quy ước chỉ số và bộ đếm, minh chứng cần
giữ, cách kiểm tra bằng tay, đóng gói nộp bài và bảng chấm điểm nằm trong
[`Ngonday/README.md`](Ngonday/README.md).

## Biên dịch và chạy nhanh

Mở terminal tại thư mục `Ngonday` (thư mục chứa `main.c`, giữ `data/` cùng
cấp), thay `XX` bằng mã nhóm:

Windows, PowerShell có GCC:

```powershell
cd Ngonday
gcc -std=c11 -Wall -Wextra -pedantic (Get-ChildItem *.c).Name -o ac2050.exe
.\ac2050.exe common
.\ac2050.exe team XX normal
.\ac2050.exe team XX edge
```

Linux hoặc macOS:

```bash
cd Ngonday
gcc -std=c11 -Wall -Wextra -pedantic *.c -o ac2050
./ac2050 common
./ac2050 team XX normal
./ac2050 team XX edge
```

Thông báo `CHUA LAM` nghĩa là chương trình vừa gọi đến một hàm còn trống cần
nhóm tự cài đặt.

## Quy định sử dụng AI

Sinh viên được dùng AI để học khái niệm, cú pháp, ý nghĩa thông báo lỗi, ví dụ
trên bài toán khác và nhận góp ý gỡ lỗi trên phương án hoặc mã đã tự viết.
Không yêu cầu hoặc sử dụng lời giải, giả mã chi tiết hay bản vá do AI tạo riêng
cho năm hàm được giao. Nhóm tự chọn tình huống kiểm tra, tự ghi dự đoán, kết
quả và lời giải thích; khai báo việc sử dụng AI trong báo cáo.
