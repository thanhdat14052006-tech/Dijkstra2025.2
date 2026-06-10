#include "ConsoleMenu.h"
#include "FileManager.h"
#include <bits/stdc++.h>
using namespace std;

ConsoleMenu::ConsoleMenu() {}

string ConsoleMenu::prompt(const string& msg) {
    cout << msg;
    string s; getline(cin, s);
    return s;
}

int ConsoleMenu::promptInt(const string& msg) {
    cout << msg;
    int v; cin >> v;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return v;
}

void ConsoleMenu::pause() {
    cout << "\n  [ Nhấn Enter để tiếp tục... ]";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void ConsoleMenu::clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void ConsoleMenu::run() {
    string defaultFile = "map_data.txt";

    if (FileManager::exists(defaultFile)) {
        bool ok = graph.loadFromFile(defaultFile);
        currentFile = defaultFile;
        if (ok)
            cout << "\n\033[1;32m Đã đọc file: " << currentFile
            << "  (" << graph.getVertices().size() << " địa điểm, "
            << (graph.getEdges().size() / 2) << " đường)"
            << "  [auto-save: BẬT]\033[0m\n";
        else
            cout << "\n\033[1;31m File tồn tại nhưng đọc thất bại: " << defaultFile << "\033[0m\n";
    }
    else {
        cout << "\n\033[1;33m Không tìm thấy '" << defaultFile << "' trong thư mục hiện tại.\033[0m\n";
        cout << "\033[1;33m  Hãy tạo file theo định dạng:\033[0m\n\n";
        cout << "    VERTICES\n";
        cout << "    TenDiaDiem1\n";
        cout << "    TenDiaDiem2\n";
        cout << "    EDGES\n";
        cout << "    TenDiaDiem1 TenDiaDiem2 KhoangCach\n\n";

        cout << "  Nhập đường dẫn file (hoặc Enter để bỏ qua): ";
        string path; getline(cin, path);

        if (!path.empty() && FileManager::exists(path)) {
            graph.loadFromFile(path);
            currentFile = path;
            cout << "\033[1;32m Đã đọc: " << path << "\033[0m\n";
        }
        else if (!path.empty()) {
            cout << "\033[1;31m Không tìm thấy file: " << path << "\033[0m\n";
            cout << "  Bắt đầu với đồ thị rỗng.\n";
        }
        else {
            cout << "  Bắt đầu với đồ thị rỗng.\n";
        }
    }

    menuMain();
}

void ConsoleMenu::menuMain() {
    while (true) {
        clearScreen();
        cout << "╔══════════════════════════════════════╗\n";
        cout << "║   DIJKSTRA SHORTEST PATH FINDER      ║\n";
        cout << "║   File: " << left << setw(29) << currentFile
            << "║\n";
        cout << "╠══════════════════════════════════════╣\n";
        cout << "║  1. Xem đồ thị (ASCII)               ║\n";
        cout << "║  2. Tìm đường ngắn nhất              ║\n";
        cout << "║  3. Quản lý đồ thị                   ║\n";
        cout << "║  4. Thoát                            ║\n";
        cout << "╚══════════════════════════════════════╝\n";
        cout << "  Chọn: ";

        int choice; cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
        case 1:
            clearScreen();
            Visualizer::drawGraph(graph);
            pause(); break;
        case 2: menuFindPath();  break;
        case 3: menuManage();    break;
        case 4:
            cout << "\n  Tạm biệt!\n";
            return;
        default:
            cout << "  \033[31m Lựa chọn không hợp lệ!\033[0m\n";
            pause();
        }
    }
}

void ConsoleMenu::menuFindPath() {
    clearScreen();
    cout << "\n\033[1m── TÌM ĐƯỜNG NGẮN NHẤT ──\033[0m\n";
    Visualizer::drawGraph(graph);

    string start = prompt("  Điểm xuất phát: ");
    if (!graph.hasVertex(start)) { cout << "  \033[31m Không tìm thấy: " << start << "\033[0m\n"; pause(); return; }
    string end = prompt("  Điểm đến:       ");
    if (!graph.hasVertex(end)) { cout << "  \033[31m Không tìm thấy: " << end << "\033[0m\n"; pause(); return; }

    DijkstraResult result = graph.dijkstra(start, end);
    Visualizer::drawPath(graph, result);

    pause();
}

// MENU QUẢN LÝ 

void ConsoleMenu::menuManage() {
    while (true) {
        clearScreen();
        cout << "╔══════════════════════════════════════╗\n";
        cout << "║        QUẢN LÝ ĐỒ THỊ                ║\n";
        cout << "╠══════════════════════════════════════╣\n";
        cout << "║  Đỉnh (địa điểm):                    ║\n";
        cout << "║    1. Thêm địa điểm                  ║\n";
        cout << "║    2. Xóa địa điểm                   ║\n";
        cout << "╠══════════════════════════════════════╣\n";
        cout << "║  Cạnh (đường đi):                    ║\n";
        cout << "║    3. Thêm đường đi                  ║\n";
        cout << "║    4. Xóa đường đi                   ║\n";
        cout << "╠══════════════════════════════════════╣\n";
        cout << "║    0. Quay lại                       ║\n";
        cout << "╚══════════════════════════════════════╝\n";
        cout << "  Chọn: ";

        int choice; cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
        case 1: menuAddVertex();    break;
        case 2: menuRemoveVertex(); break;
        case 3: menuAddEdge();      break;
        case 4: menuRemoveEdge();   break;
        case 0: return;
        default:
            cout << "  \033[31m Lựa chọn không hợp lệ!\033[0m\n";
            pause();
        }
    }
}

void ConsoleMenu::menuAddVertex() {
    clearScreen();
    cout << "\n\033[1m── THÊM ĐỊA ĐIỂM ──\033[0m\n";
    Visualizer::drawGraph(graph);

    string name = prompt("  Tên địa điểm mới: ");
    if (name.empty()) {
        cout << "  \033[31m Tên không được để trống!\033[0m\n";
        pause(); return;
    }
    if (graph.hasVertex(name)) {
        cout << "  \033[33m Địa điểm '" << name << "' đã tồn tại!\033[0m\n";
        pause(); return;
    }

    graph.addVertex(name);

    // Auto-save
    if (!currentFile.empty()) {
        graph.setAutoSave(true);
        graph.saveAs(currentFile);
    }

    cout << "  \033[32m Đã thêm: " << name << "\033[0m\n";
    pause();
}

void ConsoleMenu::menuRemoveVertex() {
    clearScreen();
    cout << "\n\033[1m── XÓA ĐỊA ĐIỂM ──\033[0m\n";
    Visualizer::drawGraph(graph);

    if (graph.getVertices().empty()) {
        cout << "  \033[33m Đồ thị chưa có địa điểm nào!\033[0m\n";
        pause(); return;
    }

    string name = prompt("  Tên địa điểm cần xóa: ");
    if (!graph.hasVertex(name)) {
        cout << "  \033[31m Không tìm thấy: " << name << "\033[0m\n";
        pause(); return;
    }

    // Đếm số cạnh bị ảnh hưởng
    int affected = 0;
    for (auto& e : graph.getEdges())
        if (e.getFrom() == name || e.getTo() == name) affected++;
    affected /= 2; // bidirectional

    if (affected > 0) {
        cout << "  \033[33m Cảnh báo: xóa đỉnh này sẽ xóa " << affected
            << " đường đi liên quan!\033[0m\n";
        string confirm = prompt("  Xác nhận xóa? (y/n): ");
        if (confirm != "y" && confirm != "Y") {
            cout << "  Đã hủy.\n"; pause(); return;
        }
    }

    graph.removeVertex(name);

    if (!currentFile.empty()) {
        graph.setAutoSave(true);
        graph.saveAs(currentFile);
    }

    cout << "  \033[32m Đã xóa địa điểm: " << name << "\033[0m\n";
    pause();
}

void ConsoleMenu::menuAddEdge() {
    clearScreen();
    cout << "\n\033[1m── THÊM ĐƯỜNG ĐI ──\033[0m\n";
    Visualizer::drawGraph(graph);

    if (graph.getVertices().size() < 2) {
        cout << "  \033[33m Cần ít nhất 2 địa điểm để thêm đường!\033[0m\n";
        pause(); return;
    }

    string from = prompt("  Từ địa điểm: ");
    if (!graph.hasVertex(from)) {
        cout << "  \033[31m Không tìm thấy: " << from << "\033[0m\n";
        pause(); return;
    }

    string to = prompt("  Đến địa điểm: ");
    if (!graph.hasVertex(to)) {
        cout << "  \033[31m Không tìm thấy: " << to << "\033[0m\n";
        pause(); return;
    }

    if (from == to) {
        cout << "  \033[31m Điểm đi và điểm đến không được trùng nhau!\033[0m\n";
        pause(); return;
    }

    if (graph.hasEdge(from, to)) {
        cout << "  \033[33m Đường đi giữa '" << from << "' và '" << to << "' đã tồn tại!\033[0m\n";
        pause(); return;
    }

    int weight = promptInt("  Khoảng cách (m): ");
    if (weight <= 0) {
        cout << "  \033[31m Khoảng cách phải lớn hơn 0!\033[0m\n";
        pause(); return;
    }

    graph.addEdge(from, to, weight, true);

    if (!currentFile.empty()) {
        graph.setAutoSave(true);
        graph.saveAs(currentFile);
    }

    cout << "  \033[32m Đã thêm đường: " << from << " <-> " << to
        << " (" << weight << " m)\033[0m\n";
    pause();
}

void ConsoleMenu::menuRemoveEdge() {
    clearScreen();
    cout << "\n\033[1m── XÓA ĐƯỜNG ĐI ──\033[0m\n";
    Visualizer::drawGraph(graph);

    if (graph.getEdges().empty()) {
        cout << "  \033[33m Đồ thị chưa có đường đi nào!\033[0m\n";
        pause(); return;
    }

    string from = prompt("  Từ địa điểm: ");
    if (!graph.hasVertex(from)) {
        cout << "  \033[31m Không tìm thấy: " << from << "\033[0m\n";
        pause(); return;
    }

    string to = prompt("  Đến địa điểm: ");
    if (!graph.hasVertex(to)) {
        cout << "  \033[31m Không tìm thấy: " << to << "\033[0m\n";
        pause(); return;
    }

    if (!graph.hasEdge(from, to)) {
        cout << "  \033[31m Không có đường đi giữa '" << from << "' và '" << to << "'!\033[0m\n";
        pause(); return;
    }

    graph.removeEdge(from, to);

    if (!currentFile.empty()) {
        graph.setAutoSave(true);
        graph.saveAs(currentFile);
    }

    cout << "  \033[32m Đã xóa đường: " << from << " <-> " << to << "\033[0m\n";
    pause();
}