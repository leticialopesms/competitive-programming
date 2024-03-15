#include <iostream>
#include <vector>

int main() {

    int k, n, m;
    std::cin >> k >> n >> m;

    std::vector<std::vector<int>> capacity(k, std::vector<int>(n, 0));
    std::vector<std::vector<int>> customers(k, std::vector<int>(n, 0));
    std::vector<std::vector<int>> dp(k, std::vector<int>(n, 0));

    for (int i = 0; i < m; i++) {
        int u, v, d, z;
        std::cin >> u >> v >> d >> z;
        capacity[u - 1][d - 1] += z;
        capacity[v - 1][d - 1] -= z;
    }

    int a, b, c;

    for (int i = 0; i < k; i++) {
        for (int j = 0; j < n; j++) {
            std:: cin >> a >> b >> c;
            customers[--a][--b] = c;
        }
    }

    // Print the customers matrix
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < n; j++) {
            std::cout << customers[i][j] << " ";
        }
        std::cout << std::endl;
    }

    bool optimal = true;
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < n; j++) {
            dp[i][j] += customers[i][j];
            if (dp[i][j] > capacity[i][j]) {
                optimal = false;
                break;
            }
        }
        if (!optimal) {
            break;
        }
    }

    if (optimal) {
        std::cout << "optimal" << std::endl;
    } else {
        std::cout << "suboptimal" << std::endl;
    }

    return 0;
}