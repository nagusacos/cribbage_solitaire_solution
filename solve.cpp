#include <iostream>
#include <vector>
using namespace std;

int card[4][13];
int top[4];
vector<int> S;

int value(int card) {
	return (card <= 10 ? card : 10);
}

int score() {
	int sum = 0;

	int L[14]{};
	int total = 0;
	for (const int& a : S) {
		L[a]++;
		total = value(a);
	}
	if (S[0] == 11)
		sum += 2;//score rule (1)
	if (total == 15)
		sum += 2;//score rule (2)
	if (total == 31)
		sum += 2;//score rule (3)
	int continuous = 0;
	for (int i = 1;i <= 13;i++) {//counting cards
		if (L[i] > 0) {
			sum += (L[i] - 1) * L[i];//score rule (4)
			continuous++;
		}
		else {
			if (continuous >= 3)
				sum += continuous;//score rule (5)
			continuous = 0;
		}

	}

	return sum;
}

int take(int i, int j, int total) {
	bool check = false;
	for (int k = 0;k < 4;k++) {
		if (top[k] >= 13)
			continue;
		int c = card[k][top[k]];
		if (total + c <= 31) {
			take(k, top[k], total + c);
			S.push_back(c);//
		}
		check = true;
	}

	if (!check) {
		return score();
	}
	return 0;
}

int find_max() {
	return 0;
}

void score_debug() {
	for (int total = 0;;) {
		int term;
		cin >> term;
		S.push_back(term);
		total += value(term);
		if (total > 31)
			break;
	}
	for (const int& a : S) {
		cout << a << " ";
	}
	cout << " ==> " << score() << "\n";
	S.clear();
}

void solve() {
	for (int i = 0;i < 4;i++) {
		for (int j = 0;j < 13;j++) {
			cin >> card[i][j];
		}
	}
}


int main() {
	cin.tie(0)->sync_with_stdio(0);
	cout.tie(0);

	score_debug();
}