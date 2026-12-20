# AC2050 — Bài tập lớn: Đăng ký lớp học

Repo gồm `Giang-work/` chứa toàn bộ tệp gốc và `Ngonday/` là thư mục làm bài của nhóm, chứa bản sao code và dữ liệu từ bộ sườn gốc. Đề bài, phiếu nhiệm vụ theo nhóm và mẫu báo cáo nằm ở `Giang-work/documents/`.

> Nhiệm vụ riêng cần làm: **`team05`** và **`team07`**
> Bốn hàm chung vẫn phải làm như mọi nhóm

## Nhiệm vụ trọng tâm: team05 và team07

Ngoài bốn hàm chung, phần việc ở đây tập trung vào hai hàm riêng:

| Hàm | Tệp | Nội dung | Lệnh kiểm tra |
|---|---|---|---|
| `team05` | `ch05_stack_queue_assignment.c` | Dùng một bản ghi thay đổi để khôi phục người đã hủy đăng ký; nếu từng có người được cấp chỗ thay thế, đưa người đó ra khỏi lớp và về đầu hàng chờ | `team 05 normal`, `team 05 edge` |
| `team07` | `ch06_sorting_assignment.c` | Một lượt chèn ổn định theo số chỗ trống tăng dần, trả số lần dịch; giữ thứ tự ban đầu khi số chỗ trống bằng nhau và giữ nguyên phần mảng ngoài lượt chèn | `team 07 normal`, `team 07 edge` |

Bốn tiêu chí chấm của `team05`: khôi phục người đã hủy khi không ai được cấp
chỗ; người từng thay thế rời khỏi lớp sau hoàn tác; người đó về đúng đầu hàng
chờ; hai lần hoàn tác liên tiếp phục hồi đúng lớp và hàng sau từng lần gọi.

Bốn tiêu chí chấm của `team07`: chèn đúng vị trí vào đoạn đã sắp; giữ thứ tự
ban đầu khi số chỗ trống bằng nhau; đếm đúng số bản ghi dịch; giữ nguyên bản
ghi ngoài lượt chèn.

Phiếu chi tiết: `team05.pdf` và `team07.pdf` trong thư mục `documents/` của
bộ sườn gốc.

## Sơ đồ trực quan

### Luồng đăng ký, hủy và hoàn tác

```mermaid
flowchart TD
    A[Sinh viên xin đăng ký lớp] --> B{Lớp còn chỗ?}
    B -->|Còn chỗ| C[Vào danh sách đã đăng ký]
    B -->|Hết chỗ| D[Vào cuối hàng chờ]
    C --> E[Có người hủy đăng ký]
    E --> F{Hàng chờ có người?}
    F -->|Có| G[Người đầu hàng chờ được cấp chỗ]
    F -->|Không| H[Lớp còn một chỗ trống]
    G --> I[Hoàn tác]
    I --> J[Người đã hủy trở lại lớp]
    J --> K[Người từng được cấp chỗ về đầu hàng chờ]
```

### Sáu hàm nằm ở file nào

```mermaid
flowchart LR
    subgraph N[Thư mục Ngonday]
        F5[ch05_stack_queue_assignment.c] --> A1[append_queue_node]
        F5 --> A2[team05]
        F6[ch06_sorting_assignment.c] --> B1[shift_element_right]
        F6 --> B2[team07]
        F7[ch07_searching_assignment.c] --> C1[narrow_search_range]
        F8[ch08_trees_assignment.c] --> D1[traverse_inorder]
    end
```

### Cấu trúc repo

```mermaid
flowchart TD
    R[Repo] --> G[Giang-work: bản gốc để đối chiếu]
    R --> N[Ngonday: thư mục làm bài]
    R --> M[README.md: tài liệu chung]
    G --> G1[18 tệp code và header]
    G --> G2[data: 6 CSV mẫu]
    G --> G3[documents: đề bài, phiếu 15 nhóm, mẫu báo cáo]
    N --> N1[18 tệp code và header]
    N --> N2[data: 6 CSV mẫu]
```

### Quy trình làm một hàm

```mermaid
flowchart LR
    A[Đọc chú thích trên hàm] --> B[Đọc tệp h và phiếu nhiệm vụ]
    B --> C[Vẽ trạng thái trước và sau]
    C --> D[Ghi dự đoán]
    D --> E[Viết code vào thân hàm]
    E --> F[Biên dịch bằng GCC]
    F --> G[Chạy common và normal, edge]
    G --> H{Kết quả khớp dự đoán?}
    H -->|Chưa| C
    H -->|Khớp| I[Ghi minh chứng]
```

### Phân bổ điểm của một sinh viên

```mermaid
pie title Điểm bài tập lớn, thang 10
    "Phần chung" : 3
    "Nhiệm vụ riêng" : 2
    "Kiểm tra bằng tay" : 1
    "Trắc nghiệm cá nhân" : 2
    "Vấn đáp cá nhân" : 2
```

## Tóm tắt đề bài

> Đây là bản tóm tắt để tra cứu nhanh, không thay thế đề gốc. Đề đầy đủ nằm ở
> `Giang-work/documents/ac2050_assignment.pdf`; phiếu nhiệm vụ riêng của từng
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
ngoài các thân hàm được giao, và giữ nguyên các hàm của nhóm khác trong cùng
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

## Yêu cầu của đề bài

Bài tập lớn chiếm 30% điểm học phần. Mỗi sinh viên tối đa 6 điểm nhóm và 4
điểm cá nhân. Nhóm hai đến bốn sinh viên hoàn thiện chương trình trong bốn
tuần; tuần thứ năm, nhóm chạy chương trình đã nộp và từng thành viên giải
thích kết quả khi giảng viên thay đổi đầu vào.

Yêu cầu cụ thể:

- Hoàn thiện bốn hàm chung và nhiệm vụ riêng được giao. Ở đây nhiệm vụ riêng
  gồm cả `team05` và `team07`, tổng cộng sáu hàm.
- Chỉ thay đổi thân các hàm được giao. Giữ nguyên tên hàm, kiểu trả về, tham
  số, `main.c`, mọi tệp `.h`, mã hỗ trợ, dữ liệu mẫu, cách gọi lệnh, định dạng
  đầu ra và hàm của nhóm khác.
- Không thêm hàm phụ, tệp mã nguồn hay khai báo mới ngoài thân hàm được giao.
  In tạm, đổi đầu vào hoặc sửa CSV để thử chỉ làm trên bản sao riêng.
- Giữ minh chứng phần chung: quyết định nhận/chờ, hàng chờ và hoàn tác, sắp
  xếp và tìm kiếm, cây và đệ quy.
- Với mỗi nhiệm vụ riêng, phân tích bốn tình huống ứng với bốn tiêu chí chấm:
  chạy một tình huống thường và một tình huống dễ sai, ghi dự đoán trước khi
  chạy; hai tình huống còn lại chỉ ghi dự đoán và lý do. Ít nhất một đầu vào
  do nhóm tự chọn.
- Nộp qua Microsoft Teams: báo cáo `teamXX_report.docx` theo mẫu, gói
  `teamXX.zip` gồm mã nguồn, dữ liệu CSV, lệnh biên dịch và chạy, bảng phân
  công, khai báo sử dụng AI, minh chứng và hai lượt kiểm tra bằng tay.
- Điểm cá nhân gồm trắc nghiệm giấy bốn câu trong sáu phút và vấn đáp, trong
  đó giảng viên thay đổi đầu vào và yêu cầu dự đoán trước khi chạy.

## Phân tích hướng làm

Bản chất bài này không phải xây hệ thống đăng ký hoàn chỉnh, mà là vận dụng
cấu trúc dữ liệu và thuật toán vào một sườn có sẵn, rồi chứng minh nhóm hiểu
cách chương trình vận hành. Code mỗi hàm không dài; điểm khó là trạng thái đi
kèm phải luôn đúng sau mỗi thao tác.

Sáu hàm cần làm, hiểu bằng lời thường:

1. `append_queue_node`: thêm một người vào cuối hàng chờ. Cần hiểu quan hệ
   giữa con trỏ đầu, con trỏ đuôi và số người chờ khi hàng rỗng, một người và
   nhiều người.
2. `shift_element_right`: trong sắp xếp chèn, dịch một phần tử sang phải một
   ô để lấy chỗ trống. Cần hiểu chỉ số nào đang dịch và bộ đếm dịch tăng khi
   nào.
3. `narrow_search_range`: trong tìm kiếm nhị phân, thu hẹp đoạn ứng viên sau
   một lần so sánh. Cần hiểu bất biến đoạn nửa mở và trường hợp đoạn còn một
   phần tử.
4. `traverse_inorder`: duyệt cây theo thứ tự trái, gốc, phải và ghi mã học
   phần vào danh sách kết quả. Cần hiểu điều kiện dừng đệ quy và vì sao dãy
   thu được tăng dần.
5. `team05`: hoàn tác một lần hủy đăng ký từ bản ghi thay đổi. Cần hiểu trạng
   thái lớp và hàng chờ trước, trong và sau khi cấp chỗ, nhất là trường hợp
   không ai được cấp chỗ và hai lần hoàn tác liên tiếp.
6. `team07`: một lượt chèn ổn định theo số chỗ trống tăng dần, trả số lần
   dịch. Cần hiểu tính ổn định khi số chỗ trống bằng nhau và vì sao phần mảng
   ngoài lượt chèn phải giữ nguyên.

Cách tư duy chung cho từng hàm: đọc hợp đồng hàm, vẽ trạng thái trước và sau
trên giấy với dữ liệu nhỏ, ghi dự đoán, viết mã, chạy kiểm tra, đối chiếu.
Trường hợp biên và câu hỏi tự kiểm cho từng nhóm chủ đề nằm ở mục "Hướng dẫn
tự làm và tự kiểm tra" bên dưới.

## Thao tác mở file và chỉnh sửa

Chỉ cần mở bốn tệp trong thư mục `Ngonday/` để viết code:

| Tệp mở lên | Hàm cần viết | Vị trí trong tệp |
|---|---|---|
| `ch05_stack_queue_assignment.c` | `append_queue_node`, `team05` | Dòng 6 và dòng 45 |
| `ch06_sorting_assignment.c` | `shift_element_right`, `team07` | Dòng 6 và dòng 14 |
| `ch07_searching_assignment.c` | `narrow_search_range` | Dòng 6 |
| `ch08_trees_assignment.c` | `traverse_inorder` | Dòng 6 |

Quy trình cho từng hàm:

1. Mở tệp, tìm tên hàm, đọc phần chú thích mô tả yêu cầu ngay trên hàm.
2. Mở tệp `.h` cùng chương và `dsa.h` để xem kiểu dữ liệu liên quan. Chỉ đọc,
   không sửa tệp `.h`.
3. Đọc phiếu nhiệm vụ trong `Giang-work/documents/`, ví dụ `team05.pdf` và
   `team07.pdf`, để nắm bốn tiêu chí chấm.
4. Vẽ trạng thái trước và sau, ghi dự đoán kết quả trước khi viết mã.
5. Viết code vào đúng thân hàm, thay phần `TODO` và dòng báo `CHUA LAM`. Giữ
   nguyên tên hàm, tham số, kiểu trả về và các hàm khác trong tệp.
6. Lưu tệp, mở PowerShell tại thư mục `Ngonday`, biên dịch và chạy:

```powershell
cd Ngonday
gcc -std=c11 -Wall -Wextra -pedantic (Get-ChildItem *.c).Name -o ac2050.exe
.\ac2050.exe common
.\ac2050.exe team 05 normal
.\ac2050.exe team 05 edge
.\ac2050.exe team 07 normal
.\ac2050.exe team 07 edge
```

7. Đối chiếu kết quả với dự đoán. Còn `CHUA LAM` ở đâu là hàm đó chưa viết
   hoặc viết chưa đúng chỗ. Làm xong hàm nào kiểm tra ngay hàm đó.

Thứ tự làm gợi ý: bốn hàm chung theo thứ tự chương 5, 6, 7, 8, rồi `team05`,
cuối cùng `team07`.

Tệp chỉ đọc, không sửa: `main.c`, `support.c`, `data_csv.c`, mọi tệp `.h`,
mã hỗ trợ `ch05_stack_queue.c`, `ch07_searching.c`, `ch08_trees.c` và dữ liệu
trong `Ngonday/data/`. Thư mục `Giang-work/` là bản gốc để đối chiếu, không
làm bài trong đó.

## Hướng dẫn tự làm và tự kiểm tra

Phần này giúp nhóm tự học và tự thiết kế kiểm tra. Đây không phải lời giải hay
giả mã cho năm hàm được giao: nhóm tự đọc phiếu nhiệm vụ, tự quyết định cách
cài đặt, tự viết mã và tự ghi dự đoán, kết quả, lời giải thích.

### Cách tiếp cận một hàm được giao

1. Đọc phiếu nhiệm vụ và phần chú thích quanh hàm trong tệp `.c`, ghi lại hợp
   đồng của hàm: dữ liệu vào, kết quả ghi qua tham số đầu ra, giá trị trả về,
   trạng thái phụ phải giữ đúng sau khi hàm kết thúc.
2. Vẽ trạng thái trước và sau trên giấy với dữ liệu nhỏ tự chọn. Đánh dấu rõ
   con trỏ, chỉ số, vị trí và bộ đếm nào thay đổi, cái nào phải giữ nguyên.
3. Tự trả lời các câu hỏi tự kiểm ở mục tương ứng bên dưới trước khi viết mã.
4. Viết mã trong đúng thân hàm được giao, biên dịch với
   `-Wall -Wextra -pedantic` và xử lý mọi cảnh báo.
5. Chạy `common`, `normal`, `edge`, rồi tự tạo thêm dữ liệu trên bản sao riêng
   cho các nhóm trường hợp biên bên dưới. Ghi dự đoán trước khi chạy.
6. Khi kết quả lệch dự đoán, thu nhỏ dữ liệu tới trường hợp sai nhỏ nhất, theo
   dõi từng biến bằng trình gỡ lỗi hoặc in tạm trên bản sao riêng, rồi tự sửa.

### Mô hình dữ liệu cần nắm

| Kiểu | Vai trò cần hiểu |
|---|---|
| `Id` | Mã học phần hoặc mã sinh viên, lưu dưới dạng chuỗi |
| `Key` | Khóa nhận diện một lớp gồm mã học phần, mã lớp, học kỳ và năm |
| `Record` | Thông tin một lớp trong danh mục: khóa, sức chứa, sĩ số hiện tại |
| `Catalog` | Mảng động các `Record`; số phần tử đang dùng khác dung lượng đã cấp phát |
| `Section` | Một lớp đang vận hành: danh sách đã đăng ký, hàng chờ, lịch sử thay đổi |
| `QUEUE` | Hàng chờ liên kết với con trỏ đầu, con trỏ đuôi và số người chờ; ba thành phần phải luôn khớp nhau |
| `STACK` | Ngăn xếp các bản ghi thay đổi phục vụ hoàn tác |
| `Change` | Một thay đổi có thể hoàn tác: người đã hủy, có ai được cấp chỗ hay không, người được cấp chỗ |
| `BT_NODE` | Nút cây tìm kiếm nhị phân theo mã học phần, kèm số lớp của mã đó |

Câu hỏi tự kiểm chung: sĩ số, sức chứa và dung lượng mảng khác nhau thế nào?
Chỉ số mảng và vị trí hàng chờ bắt đầu từ đâu? Khi một thao tác thay đổi thành
phần lớp nhưng sĩ số không đổi, trạng thái phụ nào vẫn phải cập nhật?

### Mảng và danh mục lớp

Kiến thức cần ôn: mảng động, chỉ số và đoạn nửa mở, chèn vào mảng đã sắp,
dịch phần tử, tính ổn định khi khóa bằng nhau, phân biệt số phần tử đang dùng
với dung lượng đã cấp phát.

Câu hỏi tự kiểm:

- Vị trí chèn nằm ở đầu, giữa hay cuối mảng thì những phần tử nào phải dịch?
- Hai bản ghi có khóa bằng nhau thì thứ tự tương đối sau thao tác phải ra sao?
- Bộ đếm dịch tăng khi nào, và thao tác đặt phần tử vào chỗ trống có được tính
  là một lần dịch không?
- Mảng rỗng, mảng một phần tử và mảng đã đầy dung lượng khác nhau ở điểm nào?

Nhóm trường hợp biên cần tự thiết kế dữ liệu: mảng rỗng; một phần tử; chèn ở
đầu, giữa, cuối; khóa trùng; khóa nhỏ hơn mọi phần tử; khóa lớn hơn mọi phần
tử; mảng đã đầy dung lượng.

Lỗi thường gặp: lệch một chỉ số, ghi đè phần tử chưa kịp dịch, quên cập nhật
số phần tử đang dùng, nhầm dung lượng mảng với số bản ghi hiện có.

### Hàng chờ và ngăn xếp

Kiến thức cần ôn: danh sách liên kết đơn, con trỏ đầu và đuôi, hàng chờ vào
trước ra trước, ngăn xếp vào sau ra trước, quyền sở hữu nút và giải phóng bộ
nhớ đúng một lần.

Câu hỏi tự kiểm:

- Sau mỗi thao tác, con trỏ đầu, con trỏ đuôi và số người chờ phải thỏa quan
  hệ gì khi hàng rỗng, một người và nhiều người?
- Người được cấp chỗ khi có hủy đăng ký là ai, và bản ghi thay đổi cần lưu
  những gì để hoàn tác khôi phục đúng trạng thái trước?
- Nút nào thuộc về hàng chờ, nút nào đã tách ra và ai chịu trách nhiệm giải
  phóng nó?
- Khi nối hoặc chuyển nút giữa hai cấu trúc, trạng thái của cấu trúc nguồn sau
  thao tác phải ra sao?

Nhóm trường hợp biên cần tự thiết kế dữ liệu: hàng rỗng; một người; nhiều
người; thao tác ở đầu, giữa, cuối; mã cần tìm vắng mặt; mã trùng; hủy đăng ký
khi hàng chờ rỗng và khi có người chờ; hoàn tác ngay sau khi cấp chỗ.

Lỗi thường gặp: cập nhật con trỏ đầu mà quên con trỏ đuôi hoặc số đếm, để
con trỏ đuôi trỏ vào nút đã tách, giải phóng nút còn đang dùng, mất nút khi
nối lại liên kết.

### Sắp xếp

Kiến thức cần ôn: sắp xếp chèn, sắp xếp chọn, tính ổn định, khóa sắp xếp ghép
nhiều trường, cách đếm lần dịch và lần đổi chỗ theo quy ước của đề.

Câu hỏi tự kiểm:

- Một lượt của thuật toán xử lý đoạn nào của mảng, và phần đã sắp có tính chất
  gì sau mỗi lượt?
- Khi hai bản ghi bằng nhau theo khóa sắp xếp, thuật toán có giữ nguyên thứ tự
  tương đối của chúng không, và đề yêu cầu điều gì?
- Bộ đếm tăng ở thao tác nào; việc đặt phần tử vào vị trí cuối có tính không?
- Mảng đã sắp, mảng ngược thứ tự và mảng toàn khóa bằng nhau cho kết quả đếm
  khác nhau ra sao?

Nhóm trường hợp biên cần tự thiết kế dữ liệu: mảng rỗng; một phần tử; đã sắp;
ngược thứ tự; nhiều khóa bằng nhau; phần tử cần chèn ở đầu và ở cuối; đoạn
chưa sắp chỉ còn một phần tử.

Lỗi thường gặp: dịch thừa một phần tử, phá tính ổn định khi so sánh bằng,
đếm cả thao tác đặt phần tử, đổi chỗ làm mất phần tử khi chưa lưu tạm.

### Tìm kiếm

Kiến thức cần ôn: tìm tuần tự, tìm nhị phân trên mảng đã sắp, tìm nhảy, đoạn
nửa mở, bất biến vòng lặp, cách đếm lần so sánh khóa ghép, giá trị báo vắng
mặt theo phiếu nhiệm vụ.

Câu hỏi tự kiểm:

- Trước mỗi bước thu hẹp, đoạn ứng viên còn chứa khóa cần tìm được bảo đảm
  bằng bất biến nào?
- Đoạn ứng viên rỗng, còn một phần tử và còn hai phần tử khác nhau thế nào?
- Mỗi lần đối chiếu khóa tính mấy lần so sánh, kể cả lần tìm thấy và lần khóa
  vắng mặt?
- Kết quả cần trả là chỉ số trên mảng gốc, vị trí trong đoạn ứng viên, số lần
  so sánh hay cả ba, và chúng khác nhau ra sao?

Nhóm trường hợp biên cần tự thiết kế dữ liệu: mảng rỗng; một phần tử khớp và
không khớp; khóa ở đầu, giữa, cuối; khóa vắng nhỏ hơn mọi phần tử, nằm giữa
hai phần tử và lớn hơn mọi phần tử; nhiều bản ghi cùng mã học phần.

Lỗi thường gặp: truy cập phần tử tại biên trên của đoạn nửa mở, thu hẹp đoạn
không tiến triển gây lặp vô hạn, quên tính lần so sánh cuối, trả chỉ số tương
đối thay vì chỉ số trên mảng gốc.

### Cây tìm kiếm nhị phân và đệ quy

Kiến thức cần ôn: tính chất cây tìm kiếm nhị phân, duyệt trung tự cho dãy tăng
dần, đệ quy và điều kiện dừng, chiều cao cây và số lời gọi đệ quy cùng tồn
tại, mã đã có trong cây so với mã mới.

Câu hỏi tự kiểm:

- Với một thứ tự chèn cho trước, cây trông thế nào, và thứ tự chèn khác có thể
  cho cùng dãy duyệt trung tự nhưng chiều cao khác nhau không?
- Đệ quy dừng ở đâu, và mỗi lời gọi xử lý cây con nào?
- Khi mã đã tồn tại trong cây, điều gì thay đổi và điều gì không được tạo thêm?
- Dãy mã đã thăm khi tìm một mã vắng mặt được xác định bằng đường đi nào?

Nhóm trường hợp biên cần tự thiết kế dữ liệu: cây rỗng; một nút; mã mới nhỏ
hơn mọi mã và lớn hơn mọi mã; mã đã tồn tại; chèn theo thứ tự tăng dần tạo
cây lệch; đoạn mã cần liệt kê rỗng, chứa một mã và chứa nhiều mã.

Lỗi thường gặp: quên điều kiện dừng, duyệt sai thứ tự trái, gốc, phải, tạo
nút trùng cho mã đã có, ghi kết quả vượt quá sức chứa vùng đệm đầu ra.

### Tự đánh giá trước khi nộp

- [ ] Mỗi thành viên giải thích được hàm mình phụ trách mà không nhìn mã
- [ ] Mỗi thành viên dự đoán được kết quả khi đầu vào thay đổi một chi tiết
- [ ] Dự đoán của hai lượt kiểm tra bằng tay được ghi trước khi chạy
- [ ] Minh chứng phần chung gắn với dữ kiện cụ thể, không viết chung chung
- [ ] Bảng phân công khớp với người thực sự giải thích được từng phần
- [ ] Khai báo sử dụng AI ghi rõ công cụ, việc đã hỏi và cách tự kiểm tra

## Cấu trúc

- `Giang-work/`: toàn bộ 42 tệp gốc, gồm code, `data/` và `documents/`.
- `Ngonday/`: thư mục làm bài của nhóm; các tệp `.c` và `.h` trong đó là mã nguồn chương trình C11 mô phỏng đăng ký lớp học.
- `Ngonday/data/`: dữ liệu CSV mẫu. Giữ nguyên khi nộp; chỉ sửa trên bản sao riêng khi cần thử đầu vào khác.

## Biên dịch và chạy

Mở PowerShell trên Windows tại thư mục gốc của repo, vào thư mục `Ngonday`
(thư mục chứa `main.c`, giữ `data/` cùng cấp):

```powershell
cd Ngonday
gcc -std=c11 -Wall -Wextra -pedantic (Get-ChildItem *.c).Name -o ac2050.exe
.\ac2050.exe common
.\ac2050.exe team 05 normal
.\ac2050.exe team 05 edge
.\ac2050.exe team 07 normal
.\ac2050.exe team 07 edge
```

Thông báo `CHUA LAM` nghĩa là chương trình vừa gọi đến một hàm còn trống cần nhóm tự cài đặt.

## Phạm vi được chỉnh sửa

Chỉ thay đổi thân của năm hàm được giao, giữ nguyên tên hàm, kiểu trả về và danh sách tham số:

- [ ] `append_queue_node` trong `ch05_stack_queue_assignment.c`
- [ ] `shift_element_right` trong `ch06_sorting_assignment.c`
- [ ] `narrow_search_range` trong `ch07_searching_assignment.c`
- [ ] `traverse_inorder` trong `ch08_trees_assignment.c`
- [ ] `team05` trong `ch05_stack_queue_assignment.c`
- [ ] `team07` trong `ch06_sorting_assignment.c`

Giữ nguyên `main.c`, mọi tệp `.h`, mã hỗ trợ, dữ liệu mẫu trong `data/`, cách gọi lệnh, định dạng đầu ra và các hàm `teamXX` của nhóm khác. Không thêm hàm phụ, tệp mã nguồn hay khai báo mới ngoài các thân hàm được giao.

## Checklist làm bài

- [ ] Đọc đề chung và phiếu nhiệm vụ của nhóm trong `Giang-work/documents/`
- [ ] Chạy thử `common`, `team 05 normal`, `team 05 edge`, `team 07 normal`, `team 07 edge` trên bản sườn gốc và ghi lại kết quả ban đầu
- [ ] Phân công: mỗi thành viên ghi tên, hàm phụ trách và một tình huống sẽ kiểm tra
- [ ] Tự thiết kế và viết bốn hàm chung
- [ ] Tự thiết kế và viết hai hàm riêng `team05` và `team07`
- [ ] Kiểm tra phần chung: nhận/chờ/hoàn tác, một lượt sắp xếp chèn, số lần so sánh khi tìm kiếm, hai cây và duyệt trung thứ tự
- [ ] Phân tích bốn tình huống của nhiệm vụ riêng theo bốn tiêu chí chấm; chạy một tình huống thường và một tình huống dễ sai, ghi dự đoán trước khi chạy rồi đối chiếu kết quả thực tế
- [ ] Ít nhất một bộ dữ liệu kiểm tra do nhóm tự chọn (thử trên bản sao riêng, quay lại dữ liệu gốc trước khi nộp)
- [ ] Viết báo cáo theo mẫu `team_report_template.docx`, lưu thành `teamXX_report.docx`
- [ ] Điền bảng phân công, minh chứng và khai báo sử dụng AI của từng thành viên
- [ ] Đối chiếu với bản sườn gốc: mọi thay đổi chỉ nằm trong thân năm hàm được giao, bỏ lệnh in tạm, dùng lại dữ liệu gốc
- [ ] Biên dịch và chạy lại `common` cùng `normal`/`edge` của nhóm trước khi đóng gói nộp

## Quy định sử dụng AI

Theo đề bài: được dùng AI để học khái niệm, cú pháp, ý nghĩa thông báo lỗi và nhận góp ý gỡ lỗi trên phương án hoặc mã nhóm đã tự viết. Không yêu cầu hoặc sử dụng lời giải, giả mã chi tiết hay bản vá do AI tạo cho năm hàm được giao. Nhóm tự chọn hai tình huống kiểm tra, tự ghi dự đoán, kết quả và lời giải thích. Khai báo việc sử dụng AI đúng quy định trong báo cáo không bị trừ điểm.
