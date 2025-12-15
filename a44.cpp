#include <iostream>
using namespace std;

struct Node {
    int data;
    Node *prev, *next;
};

Node* head=NULL;

void insertFront(int x){
    Node* t=new Node;
    t->data=x; 
    t->prev=NULL; 
    t->next=head;
    if(head) {
        head->prev=t;
    }
    head=t;
}

void insertEnd(int x){
    Node* t=new Node;
    t->data=x; 
    t->next=NULL; 
    t->prev=NULL;

    if(!head){ 
        head=t; 
        return;
 }

    Node* p=head;
    while(p->next) {
        p=p->next;
    }
    p->next=t; 
    t->prev=p;
}

void insertPos(int x,int pos){
    if(pos==1){ 
        insertFront(x); 
        return; 
    }

    Node* t=new Node;
    t->data=x;

    Node* p=head;
    for(int i=1;p && i<pos-1;i++) {
        p=p->next;
    }

    if(!p) {
        return;
    }

    t->next=p->next;
    if(p->next) {
        p->next->prev=t;
    }
    p->next=t;
    t->prev=p;
}

void deleteFront(){
    if(!head) {
        return;
    }
    Node* t=head;
    head=head->next;
    if(head) {
        head->prev=NULL;
    }
    delete t;
}

void deleteEnd(){
    if(!head) {
        return;
    }
    Node* p=head;
    while(p->next) {
        p=p->next;
    }
    if(p->prev) {
        p->prev->next=NULL;
    } else {
        head=NULL;
    }
    delete p;
}

void deletePos(int pos){
    if(pos==1){ 
        deleteFront(); 
        return; 
    }
    Node* p=head;
    for(int i=1;p && i<pos;i++) {
        p=p->next;
    }
    if(!p) {
        return;
    }
    if(p->prev){ 
        p->prev->next=p->next;
    }
    if(p->next){ 
        p->next->prev=p->prev;
    }
    delete p;
}

void print(){
    Node* p=head;
    while(p){ 
        cout<<p->data<<" "; p=p->next; 
    }
}

int main(){
    int ch,x,pos;

    while(1){
        cout<<"\n1 InsertFront\n2 InsertEnd\n3 InsertPos\n4 DeleteFront\n5 DeleteEnd\n6 DeletePos\n7 Display\n8 Exit\n";
        cin>>ch;

        switch(ch){
            case 1: 
             cin>>x; insertFront(x); 
             break;
            case 2: 
             cin>>x; insertEnd(x); 
             break;
            case 3: 
             cin>>x>>pos; insertPos(x,pos); 
             break;
            case 4: 
             deleteFront(); 
             break;
            case 5: 
             deleteEnd(); 
             break;
            case 6: 
             cin>>pos; deletePos(pos); 
             break;
            case 7: 
             print(); 
             break;
            case 8: 
             return 0;
        }
    }
}
