#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
	double value;
	char denotation;
	struct Node *next;
	struct Node *prev;
}Node;

double totallost = 0;

Node *head = NULL, *tail = NULL; 

Node *createNode(double value,char denotation){
	Node *newNode = (Node *)calloc(1,sizeof(Node)); // penjabarannya tu, udah pasti ada yang NULL, kalau ga diisi.
	newNode->value = value;
	newNode->denotation = denotation;
	return newNode;
}

void push_front(double value, char denotation){
	if(!head){
		head = tail = createNode(value,denotation);
	} else {
		Node *newNode = createNode(value,denotation);
		newNode->next = head;
		head->prev = newNode;
		head = newNode;
	}
}

void push_back(double value, char denotation){
	if(!head){
		head = tail = createNode(value,denotation);
	} else {
		Node *newNode = createNode(value,denotation);
		tail->next = newNode;
		newNode->prev = tail;
		tail = newNode;
	}
}

void pop_front(){
	if(!head){
		return;
	} else if(head->next == NULL) {
		free(head);
		head = tail = NULL;
	} else {
		Node *nextNode = head->next;
		free(head);
		nextNode->prev = NULL;
		head = nextNode;
	}
}

void pop_back(){
	if(!head){
		return;
	} else if(tail->prev == NULL){
		free(head);
		head = tail = NULL;
	} else {
		Node *prevNode = tail->prev;
		free(tail);
		prevNode->next = NULL;
		tail = prevNode;
	}
}

void print(){
	if(head){
		Node *curr = head;
		
		while(curr){
			printf("%.2lf %c",curr->value,curr->denotation);
			if(curr->next != NULL){
				printf(" "); 
			} else {
				printf("\n");
			}
			curr = curr->next;
		}
	}
}

double subtraction(double A, double B){
	if(A > B){
		return (A - B); 
	} 
	return (B - A);
}

void f(){
	if(head){
		Node *it = head; 
		
		while(it){
			Node *curr = it;
			it = it->next;
			
			if(curr->denotation == 'X'){
				if(curr->prev == NULL){
					totallost += curr->value;
					pop_front();
				} else if(curr->next == NULL){
					totallost += curr->value;
					pop_back();
				} else {
					totallost += curr->value;
					Node *belakang = curr->prev; 
					Node *depan = curr->next;
					free(curr);
					belakang->next = depan;
					depan->prev = belakang;
				}
			} else if(curr->denotation == 'F'){
				if(curr->prev == NULL){
					curr->denotation = 'N';
					push_front(curr->value/2.00,'A');
					curr->value /= 2.00;
				} else if(curr->next == NULL){
					curr->denotation = 'N';
					push_back(curr->value/2.00,'A');
					curr->value /= 2.00;					
				} else {
					double valueDepan = curr->next->value;
					double valueBelakang = curr->prev->value;
					
					double C = subtraction(valueDepan,curr->value);
					double D = subtraction(valueBelakang,curr->value);
//					printf("C : %lf, D : %lf\n",C,D);
					if(D <= C){
						Node *newNode = createNode(curr->value/2.00,'A');
						Node *belakang = curr->prev;
						belakang->next = newNode;
						curr->prev = newNode;
						newNode->prev = belakang;
						newNode->next = curr;
						curr->denotation = 'N';
						curr->value /= 2.00;
					} else {
						Node *newNode = createNode(curr->value/2.00,'A');
						Node *depan = curr->next;
						curr->next = newNode;
						newNode->prev = curr;
						newNode->next = depan;
						depan->prev = newNode;
						curr->denotation = 'N';
						curr->value /= 2.00;
					}
				}
			}
		}
	}
}

int main(){
	int M; 
	scanf("%d",&M);
	
	while(M--){
		double v; char c; 
		scanf("%lf %c",&v,&c);
		push_back(v,c);
	}
	
	f();
	printf("Total Lost: %.2lf\n",totallost);
	print();
	
	return 0;
}
