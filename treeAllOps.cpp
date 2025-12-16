#include<bits/stdc++.h>
using namespace std;

class node{
    public:
        int data;
        node* left;
        node* right;
        node(int value);
};

node::node(int value){
    data=value;
    left=nullptr;
    right=nullptr;
}

class binTree{
    public:
        int findHeight(node* bindu);
        void level_order_traversal(node* bindu);
        void preorder_traversal(node* bindu);
        void inorder_traversal(node* bindu);
        void postorder_traversal(node* bindu);
};

int binTree::findHeight(node* bindu){
    if(bindu==nullptr){
        return -1;
    }
    int left_node_h=findHeight(bindu->left);
    int right_node_h=findHeight(bindu->right);
    return max(left_node_h,right_node_h)+1;
}

void binTree::level_order_traversal(node* bindu){
    if(bindu==nullptr){
        return;
    }
    queue<node*>q;
    q.push(bindu);
    while(!(q.empty())){
        node* current=q.front();
        q.pop();
        cout<<current->data<<" ";
        if(current->left!=nullptr){
            q.push(current->left);
        }
        if(current->right!=nullptr){
            q.push(current->right);
        }
    }
}

void binTree::preorder_traversal(node* bindu){
    if(bindu==nullptr){
        return;
    }
    cout<<bindu->data<<" ";
    preorder_traversal(bindu->left);
    preorder_traversal(bindu->right);
}

void binTree::inorder_traversal(node* bindu){
    if(bindu==nullptr){
        return;
    }
    preorder_traversal(bindu->left);
    cout<<bindu->data<<" ";
    preorder_traversal(bindu->right);
}

void binTree::postorder_traversal(node* bindu){
    if(bindu==nullptr){
        return;
    }
    preorder_traversal(bindu->left);
    preorder_traversal(bindu->right);
    cout<<bindu->data<<" ";
}

int main(){
    node* root=new node(1);
    node* node2=root->left=new node(2);
    node* node3=root->right=new node(3);
    node* node4=root->left->left=new node(4);
    node* node5=root->left->right=new node(5);
    node* node6=root->right->left=new node(6);
    node* node7=root->right->right=new node(7);
    node* node8=root->left->left->left=new node(8);
    node* node9=root->left->left->right=new node(9);
    node* node10=root->right->left->right=new node(10);
    node* node11=root->right->left->right->left=new node(11);
    binTree bt;
    cout<<bt.findHeight(root)<<endl;
    bt.level_order_traversal(root);
    cout<<endl;
    bt.preorder_traversal(root);
    cout<<endl;
    bt.inorder_traversal(root);
    cout<<endl;
    bt.postorder_traversal(root);
    cout<<endl;
    return 0;
}