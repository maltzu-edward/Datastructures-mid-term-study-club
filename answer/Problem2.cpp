#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
	int value;
	char c; 
	struct Node *left;
	struct Node *right;
}Node;

int totalMagicTriangle = 0;

Node *createNode(int value, char c){
	Node *newNode = (Node *)calloc(1,sizeof(Node));
	newNode->value = value;
	newNode->c = c;
	return newNode;
}

Node *insertNode(Node *root,int value, char c){
	if(!root){
		return createNode(value,c);
	} else if(value > root->value){
		root->right = insertNode(root->right,value,c);
	} else if(value < root->value){
		root->left = insertNode(root->left,value,c);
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

Node *deleteNode(Node *root,int value){
	if(!root){
		return NULL;
	} else if(value > root->value){
		root->right = deleteNode(root->right,value);
	} else if(value < root->value){
		root->left = deleteNode(root->left,value);
	} else {
		if(root->left == NULL || root->right == NULL){
			Node *temp = root->left ? root->left : root->right;
			if(!temp){
				free(root);
				root = NULL;
			} else {
				*root = *temp;
				free(temp); temp = NULL;
			}
		} else {
			Node *predecessor = getPredecessor(root->left);
			root->value = predecessor->value;
			root->c = predecessor->c;
			root->left = deleteNode(root->left,predecessor->value);
		}
	}
	return root;
}

// transversal -> 3 (inorder, preorder, postorder)

void preorder(Node *root){
	if(root){
		printf("%d %c\n",root->value,root->c);
		preorder(root->left);
		preorder(root->right);
	} 
}

void inorder(Node *root){
	if(root){
		inorder(root->left);
		printf("%d %c\n",root->value,root->c);
		inorder(root->right);
	}
}

// reverse order

void reverseorder(Node *root){
	if(root){
		reverseorder(root->right);
		printf("%d %c\n",root->value,root->c);
		reverseorder(root->left);
	}
}

void postorder(Node *root){
	if(root){
		postorder(root->left);
		postorder(root->right);
		printf("%d %c\n",root->value,root->c);
	}
}

void f(Node *root){
	if(root){
		if(root->c == 'V'){
			if(root->left != NULL && root->left->c == 'I'){
				if(root->right != NULL && root->right->c == 'R'){
					totalMagicTriangle++;
				}
			}
		}
		f(root->left);
		f(root->right);
	}
}

int main(){

	Node *root = NULL;
	
	int M; 
	scanf("%d",&M);
	
	while(M--){
		int d; char c; 
		scanf("%d %c",&d,&c);
		root = insertNode(root,d,c);
	}
	
	f(root);
	printf("%d\n",totalMagicTriangle);
	
	return 0;
}
