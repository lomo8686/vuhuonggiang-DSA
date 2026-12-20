# Ngonday — Thư mục làm bài tập lớn AC2050

Thư mục này chứa bản sao code và dữ liệu từ bộ sườn gốc để nhóm tự hoàn thiện bài tập lớn. Đề bài, phiếu nhiệm vụ theo nhóm và mẫu báo cáo nằm ở `../Giang-work/documents/`.

> Mã nhóm: **XX** (thay bằng mã nhóm được giao, ví dụ `09`)
> Hàm riêng của nhóm: **`teamXX`**

## Tóm tắt đề bài

> Đây là bản tóm tắt để tra cứu nhanh, không thay thế đề gốc. Đề đầy đủ nằm ở
> `../Giang-work/documents/ac2050_assignment.pdf`; phiếu nhiệm vụ riêng của từng
> nhóm là `team01.pdf` đến `team15.pdf` trong cùng thư mục.

### Bài toán

Trong bốn tuần, mỗi nhóm hai đến bốn sinh viên hoàn thiện một chương trình C11
mô phỏng đăng ký lớp học từ bộ sườn có sẵn. Tuần thứ năm, nhóm chạy chương
trình đã nộp và từng thành viên giải thích kết quả khi giảng viên thay đổi đầu
vào.

Tình huống trung tâm: một sinh viên xin đăng ký lớp. Nếu lớp còn chỗ, sinh
viên được thêm vào danh sách đã đăng ký; nếu lớp đã đủ sĩ số, sinh viên vào
cuối hàng chờ. Khi một người trong lớp hủy đăng ký, người đứng đầu hàng chờ
được cấp chỗ. Nếu hoàn tác ngay sau đó, người vừa hủy trở lại danh sách lớp và
người vừa được cấp chỗ trở về đầu hàng chờ. Sĩ số có thể không đổi trong quá
trình này dù thành phần lớp đã thay đổi.

Một học phần có thể mở nhiều lớp. Mỗi lớp được nhận diện bằng bốn trường: mã
học phần, mã lớp, học kỳ và năm. Mã học phần và mã sinh viên đều lưu dưới dạng
chuỗi. Khi đọc code, `Record` giữ thông tin nhận diện và sức chứa của lớp,
`Section` giữ người đang học, người đang chờ và lịch sử thay đổi có thể hoàn
tác; mảng lớp còn được dùng để sắp xếp và tìm kiếm, cây tìm kiếm nhị phân dùng
mã học phần làm khóa.

### Việc mỗi nhóm phải làm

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

Giữ nguyên `main.c`, mọi tệp `.h`, mã hỗ trợ, dữ liệu mẫu trong `data/`, cách
gọi lệnh và định dạng đầu ra. Không thêm hàm phụ, tệp mã nguồn hay khai báo mới
ngoài năm thân hàm được giao, và giữ nguyên các hàm của nhóm khác trong cùng
tệp. Được đọc và chạy toàn bộ sườn, dùng các kiểu dữ liệu, hằng số và hàm hỗ
trợ cấp sẵn theo yêu cầu của từng hàm. Muốn in tạm, đổi đầu vào hoặc sửa CSV để
thử thì chỉ làm trên bản sao riêng.

### Nhiệm vụ riêng theo mã nhóm

| Nhóm | Thao tác | Tệp chứa hàm |
|---|---|---|
| 01 | Chèn bản ghi đúng vị trí vào danh mục đã sắp, đếm số bản ghi dịch | `ch04_array_assignment.c` |
| 02 | Tìm và tháo nút theo mã khỏi hàng chờ, cập nhật đầu, đuôi, số nút | `ch05_stack_queue_assignment.c` |
| 03 | Nối hai hàng chờ bằng các nút hiện có, hàng nguồn thành rỗng | `ch05_stack_queue_assignment.c` |
| 04 | Hủy một đăng ký, cấp chỗ cho người đầu hàng nếu có, báo ai được cấp chỗ | `ch05_stack_queue_assignment.c` |
| 05 | Khôi phục trạng thái từ một bản ghi thay đổi: người đã hủy trở lại lớp, người từng được cấp chỗ về đầu hàng | `ch05_stack_queue_assignment.c` |
| 06 | Bổ sung mã chưa có vào cuối hàng, trả vị trí và cho biết có thêm mới hay không | `ch05_stack_queue_assignment.c` |
| 07 | Một lượt chèn ổn định theo số chỗ trống tăng dần, trả số lần dịch | `ch06_sorting_assignment.c` |
| 08 | Một lượt chọn trong đoạn chưa sắp: đưa lớp đông nhất lên đầu đoạn, trả chỉ số trước khi đổi | `ch06_sorting_assignment.c` |
| 09 | Ghi hai chỉ số giới hạn đoạn chứa mọi lớp của một mã học phần | `ch07_searching_assignment.c` |
| 10 | Tìm trong đoạn ứng viên của pha nhảy, trả chỉ số trên mảng gốc và tổng số lần so sánh | `ch07_searching_assignment.c` |
| 11 | Tìm lớp, ghi vị trí trước cập nhật, đưa bản ghi lên đầu, giữ thứ tự tương đối của phần còn lại | `ch07_searching_assignment.c` |
| 12 | Mỗi lần gọi xử lý một yêu cầu tìm và đổi với phần tử ngay trước nếu có, tích lũy số lần đổi | `ch07_searching_assignment.c` |
| 13 | Thêm nút đúng vị trí cho mã mới, tăng đúng một đơn vị cho mã đã có trong cây | `ch08_trees_assignment.c` |
| 14 | Tìm trên cây và ghi dãy mã đã thăm theo thứ tự, kể cả khi mã vắng | `ch08_trees_assignment.c` |
| 15 | Liệt kê tăng dần các mã nằm trong đoạn đóng cho trước | `ch08_trees_assignment.c` |

Chi tiết đầu vào, kết quả, trường hợp biên và bốn tiêu chí chấm của từng nhóm
nằm trong phiếu `teamXX.pdf` tương ứng.

### Quy ước đọc code, chỉ số và bộ đếm

- Chỉ số mảng bắt đầu từ 0; vị trí người trong hàng chờ bắt đầu từ 1.
- Mỗi lần đối chiếu khóa đang tìm với khóa của một bản ghi tính một lần so
  sánh, kể cả lần tìm thấy; khóa ghép bốn trường vẫn tính một lần.
- Mỗi lần chuyển một bản ghi đã có sang ô bên phải liền kề tính một lần dịch;
  đặt bản ghi cần chèn vào chỗ trống cuối cùng không làm tăng bộ đếm.
- Sĩ số là số sinh viên đã đăng ký lớp; sức chứa là số sinh viên tối đa lớp có
  thể nhận; dung lượng mảng là số bản ghi mảng chứa được trước khi cấp phát
  thêm. Ba đại lượng này khác nhau.
- Giá trị trả về `true` báo hàm đã xử lý yêu cầu, kể cả khi kết quả nghiệp vụ
  là mã vắng hoặc không thêm mới; kết quả nghiệp vụ ghi qua tham số đầu ra theo
  phiếu nhóm.

### Minh chứng phần chung cần giữ

- Quyết định nhận/chờ: lưu đồ hoặc giả mã và dữ kiện khiến cùng một sinh viên
  được nhận ở lớp còn chỗ nhưng phải chờ ở lớp đầy.
- Hàng chờ và hoàn tác: số bản ghi lớp hiện có, số ô mảng đã cấp phát, người
  được cấp chỗ, trạng thái trước và sau hoàn tác, vai trò của bản ghi trên đỉnh
  ngăn xếp.
- Sắp xếp và tìm kiếm: mô tả một lượt chèn; số lần so sánh của tìm tuần tự và
  tìm nhị phân trong hai lần tìm riêng biệt, một lần khóa có mặt và một lần
  khóa vắng.
- Cây: vẽ hai cây từ hai thứ tự chèn chương trình cung cấp, dự đoán dãy duyệt
  trái, gốc, phải rồi chạy đối chiếu; giải thích khi nào đệ quy dừng và chiều
  cao cây ảnh hưởng thế nào đến số lời gọi đệ quy cùng tồn tại.

### Kiểm tra bằng tay và nộp bài

Với nhiệm vụ riêng, phân tích bốn tình huống ứng với bốn tiêu chí chấm: chạy
một tình huống thường và một tình huống dễ sai, hai tình huống còn lại chỉ ghi
dự đoán và lý do. Ít nhất một bộ dữ liệu do nhóm tự chọn. Ghi dự đoán trước khi
chạy, sau khi chạy ghi kết quả thực tế quan sát được, kể cả khi khác dự đoán.

Trước khi nộp, đối chiếu với bản sườn gốc để xác nhận mọi thay đổi chỉ nằm ở
thân năm hàm được giao, bỏ lệnh in tạm, dùng lại dữ liệu gốc, biên dịch và chạy
lại `common` cùng hai chế độ `normal` và `edge` của nhóm.

Nộp qua Microsoft Teams: báo cáo chung viết theo mẫu
`team_report_template.docx`, lưu thành `teamXX_report.docx`; một đại diện đóng
gói thư mục `teamXX` thành `teamXX.zip`, giải nén thử, kiểm tra lệnh chạy và
hình trong báo cáo, rồi đính kèm tệp ZIP trong mục Bài tập của lớp, chọn nộp bài
và kiểm tra trạng thái đã nộp. Gói nộp gồm mã nguồn, dữ liệu CSV, lệnh biên dịch
và chạy, bảng phân công kèm khai báo sử dụng AI, minh chứng phần chung và hai
lượt kiểm tra nhiệm vụ riêng.

### Chấm điểm

Điểm bài tập lớn chiếm 30% điểm học phần. Điểm của từng sinh viên bằng điểm
nhóm tối đa 6 cộng điểm cá nhân tối đa 4:

| Thành phần | Điểm | Căn cứ |
|---|---:|---|
| Phần chung | 3 | Bốn hàm chung 1,5 điểm; minh chứng 1,5 điểm |
| Nhiệm vụ riêng | 2 | Bốn tiêu chí, mỗi tiêu chí 0,5 điểm |
| Hai lượt kiểm tra bằng tay | 1 | Mỗi lượt 0,25 cho đầu vào và dự đoán, 0,25 cho kết quả và nhận xét |
| Trắc nghiệm cá nhân | 2 | Bốn câu trên giấy trong sáu phút |
| Vấn đáp cá nhân | 2 | Giải thích phần phụ trách và dự đoán tác động của đầu vào thay đổi |

### Quy định sử dụng AI

Sinh viên được dùng AI để học và nhận góp ý, nhưng mỗi nhóm tự thiết kế thuật
toán, tự viết mã cho năm hàm được giao, tự chạy chương trình và chịu trách
nhiệm về bài nộp:

- Học và làm quen công cụ: được hỏi khái niệm, cú pháp C, GCC, trình gỡ lỗi, ý
  nghĩa thông báo lỗi hoặc ví dụ trên bài toán khác.
- Gỡ lỗi và nhận góp ý: khi đã có phương án hoặc mã tự viết, được hỏi nguyên
  nhân có thể gây lỗi, biến nên theo dõi hoặc nhờ đặt câu hỏi phản biện; sinh
  viên tự chọn cách sửa, sửa mã và kiểm tra lại.
- Viết năm hàm được giao: không yêu cầu hoặc sử dụng lời giải, giả mã chi tiết
  hay bản vá do AI tạo riêng cho các hàm này, kể cả tính năng sinh mã trong
  IDE; được dùng gợi ý tên biến, tên hàm và cú pháp thông thường.
- Kiểm tra và minh chứng: nhóm tự chọn tình huống, tự ghi dự đoán, kết quả và
  lời giải thích; được nhờ AI rà câu chữ sau khi viết.
- Trắc nghiệm giấy và vấn đáp: mỗi sinh viên tự trả lời, không dùng AI.

Khai báo sử dụng AI đúng quy định không bị trừ điểm. Mỗi thành viên ghi tên
công cụ, việc đã hỏi và cách tự kiểm tra; nếu không dùng AI thì ghi rõ.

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
