#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
	int value;
	struct Node *left;
	struct Node *right;
}Node;

Node *createNode(int value){
	Node *newNode = (Node *)calloc(1,sizeof(Node));
	newNode->value = value;
	return newNode;
}

Node *insertNode(Node *root, int value){
	if(!root){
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
			
			if(!temp){
				free(root);
				root = NULL;
			} else {
				Node *predecessor = getPredecessor(root->left);
				root->value = predecessor->value;
				root->left = deleteNode(root->left,predecessor->value);
			}
		}
	}
	return root;
}

Node *searchNode(Node *root,int value){
	if(!root){
		return NULL; 
	} else if(value < root->value){
		root = searchNode(root->left,value);
	} else if(value > root->value){
		root = searchNode(root->right,value);
	}
	return root;
}

// UAS B28, case tentang mau delete, value nya ga ada
// approximate value - nya. 

Node *approximateNode(Node *root,int value){
	if(!root){
		return NULL; 
	} else if(root->left != NULL && value < root->value){
		root = approximateNode(root->left,value);
	} else if(root->right != NULL && value > root->value){
		root = approximateNode(root->right,value);
	}
	return root;
}

void searchUncle(Node *root, int value, Node *temp,int *count, int *isUncleExist){
	if(root->value == value){
	 	return;
	} else if(root->left != NULL && value < root->value){
		searchUncle(root->left,value,temp,count,isUncleExist);
	} else if(root->right != NULL && value > root->value){
		searchUncle(root->right,value,temp,count,isUncleExist);
	}
	(*count)++;
//	printf("curr : %d, count: %d\n",root->value,*count);
	if(*count == 1){
		*temp = *root;
	} else if(*count == 2){
		if(root->left != NULL && root->right != NULL){
			int uncleValue = root->left->value != temp->value ? root->left->value : root->right->value;
			printf("%d\n",uncleValue);
			*isUncleExist = 1;
		}
	}
}

int main(){
	
	int M;
	scanf("%d",&M);
	Node *root = NULL;
	while(M--){
		int d;
		scanf("%d",&d);
		root = insertNode(root,d);
	}
	
	int N; 
	scanf("%d",&N);
	
	while(N--){
		int d;
		scanf("%d",&d);
		Node *temp = searchNode(root,d);
		if(!temp){
			printf("Not Found\n");
//			Node *temp1 = approximateNode(root,d);
//			printf("Approximate value: %d",temp1->value);
		} else {
//			printf("Found\n");
			int count = 0; Node *temp2 = createNode(10000); int isUncleExist = 0;
			searchUncle(root,d,temp2,&count,&isUncleExist);
			if(isUncleExist == 0) printf("-1\n");
		}
	}
	
	return 0;
}
