#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

Node* insert(Node* h, int x){
    Node* t=new Node;
    t->data=x; 
    t->next=NULL;
    if(!h) {
        return t;
    }
    Node* p=h;
    while(p->next) {
        p=p->next;
    }
    p->next=t;
    return h;
}

void split(Node* h, Node** f, Node** b) {
    if(!h || !h->next) {
        *f=h; 
        *b=NULL;
        return;
    }

    Node *slow=h,*fast=h->next;
    while(fast && fast->next){
        slow=slow->next;
        fast=fast->next->next;
    }

    *f=h;
    *b=slow->next;
    slow->next=NULL;
}

void print(Node* h){
    while(h){ 
        cout<<h->data<<" "; 
        h=h->next; }
}

int main(){
    Node* h=NULL,*f=NULL,*b=NULL;
    int n,x;
    cout<<"Enter number of elements: ";
    cin>>n;

    for(int i=0;i<n;i++){
        cin>>x;
        h=insert(h,x);
    }

    split(h,&f,&b);

    cout<<"Front: "; 
    print(f);
    cout<<"\nBack : "; 
    print(b);

    return 0;
}
