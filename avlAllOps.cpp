#include<bits/stdc++.h>
using namespace std;

class node{
    public:
        int data;
        int height;
        node* left;
        node* right;
        node* parent;
        node(int value);
};

node::node(int value){
    value=data;
    height=0;
    parent=left=right=nullptr;
}

class AVLTree{
    public:
        node* root;
        AVLTree();
        int height(node* x);
        void update_height(node* x);
        void update_ancestor_height(node* x);
        int balance_factor(node* x);
        void right_rotate(node* z);
        void left_rotate(node* z);
        void balance_node(node* z);
        void insert(int key);
        void inorder(node* x);
        void print_tree();
};

AVLTree::AVLTree(){
    root==nullptr;
}

int AVLTree::height(node* x){
    if(x==nullptr){
        return -1;
    }
    return x->height;
}

void AVLTree::update_height(node* x){
    x->height=max(height(x->left),height(x->right))+1;
}

void AVLTree::update_ancestor_height(node* x){
    node* temp=x;
    while(temp!=nullptr){
        update_height(temp);
        temp=temp->parent;
    }
}

int AVLTree::balance_factor(node* x){
    return (height(x->left)-height(x->right));
}

void AVLTree::right_rotate(node* z){
    node* y=z->left;
    node* x=y->right;
    y->parent=z->parent;
    if(z==root){
        root=y;
    } else if(z==z->parent->left){
        z->parent->left=y;
    } else if(z==z->parent->right){
        z->parent->right=y;
    }
    y->right=z;
    z->parent=y;
    z->left=x;
    if(x!=nullptr){
        x->parent=z;
    }
    update_height(z);
    update_height(y);
}

void AVLTree::left_rotate(node* z){
    node* y=z->right;
    node* x=y->left;
    y->parent=z->parent;
    if(z==root){
        root=y;
    } else if(z==z->parent->left){
        z->parent->left=y;
    } else if(z==z->parent->right){
        z->parent->right=y;
    }
    y->left=z;
    z->parent=y;
    z->right=x;
    if(x!=nullptr){
        x->parent=z;
    }
    update_height(z);
    update_height(y);
}

void AVLTree::balance_node(node* z){
    int bf=balance_factor(z);
    if(bf>1&&balance_factor(z->left)>=0){
        right_rotate(z);
    } else if(bf>1&&balance_factor(z->left)<0){
        left_rotate(z);
        right_rotate(z);
    } else if(bf<-1&&balance_factor(z->right)<=0){
        left_rotate(z);
    } else if(bf<-1&&balance_factor(z->right)>0){
        right_rotate(z);
        left_rotate(z);
    }
}

void AVLTree::insert(int key){
    node* newnode=new node(key);
    if(root==nullptr){
        root=newnode;
        return;
    }
    node* curr=root;
    node* parent=nullptr;
    while(curr!=nullptr){
        parent=curr;
        if(key<curr->data){
            curr=curr->left;
        } else{
            curr=curr->right;
        }
    }
    newnode->parent=parent;
    if(key<parent->data){
        parent->left=newnode;
    } else{
        parent->right=newnode;
    }
    update_ancestor_height(newnode);
    node* temp=newnode;
    while(temp!=nullptr){
        int bf=balance_factor(temp);
        if(bf<-1||bf>1){
            balance_node(temp);
            break;
        }
        temp=temp->parent;
    }
}

void AVLTree::inorder(node* x){
    if(x== nullptr){
        return;
    }
    inorder(x->left);
    cout<<x->data<<" ";
    inorder(x->right);
}

void AVLTree::print_tree(){
    inorder(root);
    cout<<endl;
}


int main() {
    AVLTree avl;

    avl.insert(30);
    avl.insert(20);
    avl.insert(40);
    avl.insert(10);
    avl.print_tree();

    cout << avl.height(avl.root) << endl;
    cout << avl.balance_factor(avl.root) << endl;

    avl.update_height(avl.root);
    cout << avl.height(avl.root) << endl;

    avl.update_ancestor_height(avl.root->left);
    avl.print_tree();

    avl.right_rotate(avl.root);
    avl.print_tree();

    avl.left_rotate(avl.root);
    avl.print_tree();

    avl.balance_node(avl.root);
    avl.print_tree();

    avl.inorder(avl.root);
    cout << endl;

    return 0;
}