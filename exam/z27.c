#include <stdio.h>

int main() {
	int N;
	scanf("%d", &N);
	int arr[N];
	for (int i = 0; i < N; i++) scanf("%d", &arr[i]);
	int pos = 0, neg = 0;
	for (int i = 0; i < N; i++) {
		if (arr[i] > 0) pos++;
		else if (arr[i] < 0) neg++;
	}
	if (pos > neg) printf("+\n");
	else if (neg > pos) printf("-\n");
	else printf("=\n");
	return 0;
}
