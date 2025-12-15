#include <iostream>
using namespace std;

struct Node {
    int data;
    Node *prev, *next;
};

Node* insert(Node* h, int x) {
    Node* t = new Node;
    t->data=x; 
    t->next=t->prev=NULL;
    if (!h) {
        return t;
    }
    Node* p=h;
    while(p->next) {
        p=p->next;
    }
    p->next=t; 
    t->prev=p;
    return h;
}

void bubble(Node* h) {
    if(!h){
        return;
    }
    bool sw;
    do{
        sw=false;
        Node* p=h;
        while(p->next){
            if(p->data > p->next->data){
                int tmp=p->data;
                p->data = p->next->data;
                p->next->data = tmp;
                sw=true;
            }
            p=p->next;
        }
    }while(sw);
}

void print(Node* h){
    while(h){ 
        cout<<h->data<<" "; 
        h=h->next;
     }
}

int main() {
    Node* h=NULL;
    int n,x;
    cout<<"Enter number of elements: ";
    cin>>n;
    for(int i=0;i<n;i++){
        cin>>x;
        h = insert(h,x);
    }

    cout<<"Before: "; 
    print(h);
    bubble(h);
    cout<<"\nAfter: "; 
    print(h);

    return 0;
}
