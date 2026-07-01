#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
};

struct TreeNode* Construir(int preorder[], int inorder[], int preInicio, int preFim, int inInicio, int inFim) {
    if(preInicio > preFim) {
        return NULL;
    }

    struct TreeNode* root = (struct TreeNode*)malloc(sizeof(struct TreeNode));

    root->val = preorder[preInicio];
    root->left = NULL;
    root->right = NULL;

    if(preInicio == preFim) {
        return root;
    }

    int i;
    for(i = inInicio; i <= inFim; i++) {
        if(inorder[i] == root->val) {
            break;
        }
    }

    int qtdEsquerda = i - inInicio;

    root->left = Construir(preorder, inorder, preInicio + 1, preInicio + qtdEsquerda, inInicio, i - 1);
    root->right = Construir(preorder, inorder, preInicio + qtdEsquerda + 1, preFim, i + 1, inFim);

    return root;
}

struct TreeNode* buildTree(int* preorder, int preorderSize, int* inorder, int inorderSize) {
    return Construir(preorder, inorder, 0, preorderSize - 1, 0, inorderSize - 1);
}

void ImprimirPreOrdem(struct TreeNode* root) {
    if(root!=NULL) {
        printf("%d ",root->val);
        ImprimirPreOrdem(root->left);
        ImprimirPreOrdem(root->right);
    }
}

void ImprimirEmOrdem(struct TreeNode* root) {
    if(root!=NULL) {
        ImprimirEmOrdem(root->left);
        printf("%d ",root->val);
        ImprimirEmOrdem(root->right);
    }
}

int main() {
    int preorder[] = {3, 9, 20, 15, 7};
    int inorder[] = {9, 3, 15, 20, 7};

    struct TreeNode* arv = NULL;

    arv = buildTree(preorder, 5, inorder, 5);

    printf("Percorrendo a arvore criada em pre-ordem: ");
    ImprimirPreOrdem(arv);

    printf("\nPercorrendo a arvore criada em ordem: ");
    ImprimirEmOrdem(arv);

    return 0;
}
