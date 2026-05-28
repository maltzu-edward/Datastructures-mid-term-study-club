#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
	int value;
	struct Node *left;
	struct Node *right;
}Node;

int totalNode = 0;

Node *createNode(int value){
	Node *newNode = (Node *)calloc(1,sizeof(Node));
	newNode->value = value;
	return newNode; 
}

Node *insertNode(Node *root,int value){
	if(!root){
		totalNode++;
		return createNode(value);
	} else if(value < root->value){
		root->left = insertNode(root->left,value);
	} else if(value > root->value){
		root->right = insertNode(root->right,value);
	}
	return root;
}

Node *getPredecessor(Node *root){
	if(root->right){
		root = getPredecessor(root->right);
	}
	return root;
}

Node *getSuccessor(Node *root){
	if(root->left){
		root = getSuccessor(root->left);
	}
	return root;
}

Node *deleteNode(Node *root, int value){
	if(!root){
		return NULL;
	} else if(value < root->value){
		root->left = deleteNode(root->left,value);
	} else if(value > root->value){
		root->right = deleteNode(root->right,value);
	} else {
		if(root->left == NULL || root->right == NULL){
			Node *temp = root->left ? root->left : root->right;
			totalNode--;
			if(!temp){
				free(root); root = NULL;
			} else {
				*root = *temp;
				free(temp); temp = NULL;
			}
		} else {
			Node *successor = getSuccessor(root->right);
			root->value = successor->value;
			root->right = deleteNode(root->right,successor->value);
		}
	}
	return root;
}

// inorder, reverseorder (2 solusi)

void inorder(Node *root, int *count, int K){
	if(root){
		inorder(root->left,count,K);
		(*count)++; 
		if(*count == K) printf("%d ",root->value);
		inorder(root->right,count,K);
	}
}

void reverseorder(Node *root, int *count,int K){
	if(root){
		reverseorder(root->right,count,K);
		(*count)++;
		if(*count == K) printf("%d\n",root->value);
		reverseorder(root->left,count,K);
	}
}

int main(){
	
	int M, K;
	scanf("%d %d",&M,&K);
	Node *root = NULL;
	
	while(M--){
		int v;
		scanf("%d",&v);
		root = insertNode(root,v);
	}
	
	int N; 
	scanf("%d",&N);
	
	while(N--){
		int d;
		scanf("%d",&d);
		root = insertNode(root,d);
		if(totalNode < K){
			printf("-1\n");
		} else {
			int count = 0;
			inorder(root,&count,K);
			count = 0;
			reverseorder(root,&count,K);
		}
	}
	
	return 0;
}
