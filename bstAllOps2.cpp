#include<bits/stdc++.h>
using namespace std;

class node{
    public:
        int data;
        node* parent;
        node* left;
        node* right;
        node(int value);
};

node::node(int value){
    data=value;
    parent=left=right=nullptr;
}

class bst{
    public:
        node* root;
        bst(){
            root=nullptr;
        }
        node* insert(int data);
        int tree_search(node* x,int key);
        int tree_max(node* x);
        int tree_min(node* x);
        void level_order(node* x);
        void pre_order(node* x);
        void in_order(node* x);
        void post_order(node* x);
        void print_tree();
        void predecessor(node* x);
        void successor(node* x);
        void before_after(node* x);
        int getRoot();
};

node* bst::insert(int data){
    node* newnode=new node(data);
    node* temp=root;
    node* tgt=nullptr;

    if(root==nullptr){
        root=newnode;
        return root;
    }
    while(temp!=nullptr){
        tgt=temp;
        if(newnode->data<temp->data){
            temp=temp->left;
        } else if(newnode->data>temp->data){
            temp=temp->right;
        }
    }
    newnode->parent=tgt;
    if(newnode->data<tgt->data){
        tgt->left=newnode;
        return newnode;
    } else if(newnode->data>tgt->data){
        tgt->right=newnode;
        return newnode;
    }
}

int bst::tree_search(node* x,int key){
    node* temp=x;
    while(temp!=nullptr &&  temp->data!=key){
        if(key<temp->data){
            temp=temp->left;
        } else if(key>temp->data){
            temp=temp->right;
        }
    }
    if(temp==nullptr){
        return -1;
    }
    return temp->data;
}

int bst::tree_min(node* x){
    node* temp=x;
    if(x==nullptr){
        return -1;
    }
    while(temp->left!=nullptr){
        temp=temp->left;
    }
    return temp->data;
}

int bst::tree_max(node* x){
    node* temp=x;
    if(x==nullptr){
        return -1;
    }
    while(temp->right!=nullptr){
        temp=temp->right;
    }
    return temp->data;
}

void bst::level_order(node* x){
    if (x == nullptr) {
        return;
    }
    
    queue<node*> q;
    q.push(x);
    
    while (!q.empty()) {
        node* current = q.front();
        q.pop();
        
        cout << current->data << " ";
        
        if (current->left != nullptr) {
            q.push(current->left);
        }
        if (current->right != nullptr) {
            q.push(current->right);
        }
    }
}

void bst::pre_order(node* x){
    if(x==nullptr){
        return;
    }
    cout<<x->data<<endl;
    pre_order(x->left);
    pre_order(x->right);
}

void bst::in_order(node* x){
    if(x==nullptr){
        return;
    }
    in_order(x->left);
    cout<<x->data<<endl;
    in_order(x->right);
}

void bst::post_order(node* x){
    if(x==nullptr){
        return;
    }
    post_order(x->left);
    post_order(x->right);
    cout<<x->data<<endl;
}

void bst::print_tree(){
    in_order(root);
    cout<<endl;
}

int bst::getRoot(){
    return root->data;
}
int main(){
    bst tree;
    node* root=tree.insert(50);
    node* node1=tree.insert(30);
    node* node2=tree.insert(70);
    node* node3=tree.insert(20);
    node* node4=tree.insert(40);
    node* node5=tree.insert(80);
    node* node6=tree.insert(65);
    cout<<tree.tree_search(root,40)<<endl;
    cout<<tree.tree_min(root)<<endl;
    cout<<tree.tree_max(root)<<endl;
    return 0;
}
