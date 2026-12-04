/*

 [개념 정리 - 연결 리스트(linked list)] (13장 Mini Project)
 - 교재에는 노드 구조체만 있어서 직접 작성함
 - 연결 리스트 : 노드들을 포인터로 줄줄이 연결한 자료구조
     배열은 크기 제한이 있지만, 연결 리스트는 필요할 때마다 malloc 으로 노드를 만들어 연결 -> 크기 제한 없음
 - 노드 구조체 (자기 참조 구조체)
     struct NODE {
         int data;             // 데이터
         struct NODE *link;    // 다음 노드의 주소 (마지막 노드는 NULL)
     };
 - head : 첫 번째 노드를 가리키는 포인터
     head -> [10 | ] -> [20 | ] -> [30 | NULL]
 - 끝까지 따라가기 : for (p = head; p != NULL; p = p->link)
 - 다 쓰면 노드를 하나씩 free (다음 주소를 먼저 저장해 두고 free)

*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

struct NODE {
	int data;
	struct NODE* link;	// 다음 노드
};

int main(void)
{
	struct NODE* head = NULL;	// 첫 노드
	struct NODE* tail = NULL;	// 마지막 노드
	struct NODE* p, * next;
	int value;

	printf("Enter integers (negative to stop): ");
	while (1) {
		scanf("%d", &value);
		if (value < 0) break;

		p = (struct NODE*)malloc(sizeof(struct NODE));	// 새 노드
		if (p == NULL) {
			printf("Memory allocation error\n");
			exit(1);
		}
		p->data = value;
		p->link = NULL;	// 새 노드는 마지막이므로 NULL

		if (head == NULL)	// 첫 노드
			head = p;
		else
			tail->link = p;	// 마지막 노드 뒤에 연결
		tail = p;
	}

	printf("List: ");
	for (p = head; p != NULL; p = p->link)	// 처음부터 끝까지
		printf("%d -> ", p->data);
	printf("NULL\n");

	p = head;	// 전부 반납
	while (p != NULL) {
		next = p->link;	// 다음 주소를 먼저 저장
		free(p);
		p = next;
	}

	return 0;
}
