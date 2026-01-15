#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <algorithm> // Dùng cho hàm sort
#include <cstring>   // Dùng cho hàm memset

using namespace std;

// --- DỮ LIỆU CHUNG ---
const int MAX = 12; // 11 đỉnh, khai báo 12 để dùng index 1-11
string cityNames[] = {
    "", "Ha Noi", "Hai Duong", "Hai Phong", "Hung Yen", "Bac Giang",
    "Bac Ninh", "Thai Nguyen", "Son Tay", "Hoa Binh", "Phu Ly", "Uong Bi"
};

// Hàm in tên thành phố cho đẹp
void printCity(int u) {
    cout << cityNames[u] << " (" << u << ") -> ";
}
int matrixGraph[MAX][MAX];
bool visitedMatrix[MAX];

void addEdgeMatrix(int u, int v) {
    matrixGraph[u][v] = 1;
    matrixGraph[v][u] = 1; // Đồ thị vô hướng
}

void BFS_Matrix(int start) {
    cout << "\n--- BFS SU DUNG MA TRAN KE ---\n";
    // Reset mảng đánh dấu
    memset(visitedMatrix, false, sizeof(visitedMatrix));

    queue<int> q;
    q.push(start);
    visitedMatrix[start] = true;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        printCity(u);

        // Yêu cầu: Ưu tiên số thứ tự LỚN đến BÉ
        // Do đó ta duyệt cột từ 11 về 1
        for (int v = 11; v >= 1; v--) {
            if (matrixGraph[u][v] == 1 && !visitedMatrix[v]) {
                visitedMatrix[v] = true;
                q.push(v);
            }
        }
    }
    cout << "KET THUC" << endl;
}
vector<int> listGraph[MAX];
bool visitedList[MAX];

void addEdgeList(int u, int v) {
    listGraph[u].push_back(v);
    listGraph[v].push_back(u);
}


int main() {
    
    vector<pair<int, int>> edges = {
        {1, 10}, {1, 9}, {1, 8}, {1, 7}, {1, 6}, {1, 2}, 
        {10, 4}, // Phủ Lý - Hưng Yên
        {4, 2},  // Hưng Yên - Hải Dương
        {2, 3},  // Hải Dương - Hải Phòng
        {6, 5},  // Bắc Ninh - Bắc Giang
        {6, 11}, // Bắc Ninh - Uông Bí
        {5, 11}  // Bắc Giang - Uông Bí
    };
    for (auto edge : edges) {
        addEdgeMatrix(edge.first, edge.second);
        addEdgeList(edge.first, edge.second);
    }
    BFS_Matrix(1);
    return 0;
}