#include <iostream>
#include <string>
#include <ctime>
using namespace std;

const int N = 11;
struct Record {
    string id, name, detail;
    int priority;
};
Record records[N] = {
    {"2301","Mohsin Nazir","Chicken Burger",2},
    {"2302","Ali Khan","Zinger Burger",1},
    {"2303","Sara Ahmed","Pizza",3},
    {"2304","Usman Shah","Pasta",2},
    {"2305","Ayesha Noor","Sandwich",1},
    {"2306","Bilal Ahmad","Biryani",3},
    {"2307","Hina Tariq","Shawarma",2},
    {"2308","Hamza Ali","Fries",1},
    {"2309","Zoya Malik","Pizza",3},
    {"2310","Ahmed Raza","Burger",2},
    {"2311","Fatima Noor","Pasta",1}
};
void banner() {
    time_t now=time(0); tm *t=localtime(&now);
    cout << "====================================================\n"
         << "        DATA STRUCTURES AND ALGORITHMS\n"
         << "                  ASSIGNMENT 3\n"
         << "Student Name : Mohsin Nazir\nRoll Number  : F24-0623\n";
    cout << "Date         : " << (t?asctime(t):"Unavailable") ;
    cout << "====================================================\n";
}
void printRecord(const Record& r) {
    cout << r.id << " | " << r.name << " | " << r.detail << " | P" << r.priority << "\n";
}

struct QNode { Record data; QNode* next; QNode(Record r):data(r),next(NULL){} };
class LinkedQueue {
    QNode *frontNode,*rearNode; int count;
public:
    LinkedQueue():frontNode(NULL),rearNode(NULL),count(0){}
    bool isEmpty(){return frontNode==NULL;}
    void enqueue(Record r){ QNode* n=new QNode(r); if(isEmpty()) frontNode=rearNode=n; else {rearNode->next=n;rearNode=n;} count++; }
    bool dequeue(){ if(isEmpty()){cout<<"Queue is empty. Cannot dequeue.\n";return false;}
        QNode* old=frontNode; cout<<"Dequeued: ";printRecord(old->data); frontNode=frontNode->next;
        if(!frontNode) rearNode=NULL; delete old; count--; return true; }
    void front(){ if(isEmpty()) cout<<"Queue is empty.\n"; else {cout<<"Front: ";printRecord(frontNode->data);} }
    void status(){ if(isEmpty()) cout<<"Front: NONE | Rear: NONE | Size: 0\n";
        else cout<<"Front: "<<frontNode->data.id<<" | Rear: "<<rearNode->data.id<<" | Size: "<<count<<"\n"; }
    void display(){ if(isEmpty()){cout<<"Queue is empty.\n";return;} QNode*p=frontNode; while(p){printRecord(p->data);p=p->next;} }
    ~LinkedQueue(){while(!isEmpty()){QNode*p=frontNode;frontNode=frontNode->next;delete p;}}
};
struct PNode {Record data;PNode*next;PNode(Record r):data(r),next(NULL){}};
class PriorityQueue {
    PNode* head;
public:
    PriorityQueue():head(NULL){}
    void insert(Record r){PNode*n=new PNode(r); if(!head||r.priority<head->data.priority){n->next=head;head=n;}
        else {PNode*p=head; while(p->next && p->next->data.priority<=r.priority)p=p->next; n->next=p->next;p->next=n;} }
    void display(){if(!head){cout<<"Priority queue empty.\n";return;}for(PNode*p=head;p;p=p->next)printRecord(p->data);}
    void serveAll(){while(head){PNode*p=head;cout<<"Serving: ";printRecord(p->data);head=head->next;delete p;}}
    ~PriorityQueue(){while(head){PNode*p=head;head=head->next;delete p;}}
};
struct DNode {Record data;DNode*prev,*next;DNode(Record r):data(r),prev(NULL),next(NULL){}};
class DequeList {
    DNode*first,*last;
public:
    DequeList():first(NULL),last(NULL){}
    bool empty(){return !first;}
    void insertFront(Record r){DNode*n=new DNode(r);if(empty())first=last=n;else{n->next=first;first->prev=n;first=n;}}
    void insertRear(Record r){DNode*n=new DNode(r);if(empty())first=last=n;else{last->next=n;n->prev=last;last=n;}}
    void deleteFront(){if(empty()){cout<<"Deque empty.\n";return;}DNode*p=first;cout<<"Delete front: "<<p->data.id<<"\n";first=first->next;if(first)first->prev=NULL;else last=NULL;delete p;}
    void deleteRear(){if(empty()){cout<<"Deque empty.\n";return;}DNode*p=last;cout<<"Delete rear: "<<p->data.id<<"\n";last=last->prev;if(last)last->next=NULL;else first=NULL;delete p;}
    void display(){if(empty()){cout<<"Deque empty.\n";return;}for(DNode*p=first;p;p=p->next)printRecord(p->data);}
    ~DequeList(){while(first){DNode*p=first;first=first->next;delete p;}}
};
void linearSearch(string key){int c=0;bool found=false;for(int i=0;i<N;i++){c++;if(records[i].id==key){found=true;cout<<"Found at index "<<i<<": ";printRecord(records[i]);break;}}
    if(!found)cout<<"Not found. ";cout<<"Comparisons: "<<c<<"\n";}
void binarySearch(string key){Record a[N];for(int i=0;i<N;i++)a[i]=records[i];
    for(int i=0;i<N-1;i++)for(int j=0;j<N-i-1;j++)if(a[j].id>a[j+1].id){Record t=a[j];a[j]=a[j+1];a[j+1]=t;}
    int low=0,high=N-1,c=0;bool found=false;while(low<=high){int mid=(low+high)/2;c++;cout<<"low="<<low<<" mid="<<mid<<" high="<<high<<"\n";
        if(a[mid].id==key){found=true;cout<<"Found: ";printRecord(a[mid]);break;}if(a[mid].id<key)low=mid+1;else high=mid-1;}
    if(!found)cout<<"Not found. ";cout<<"Comparisons: "<<c<<"\n";}
int main(){banner();int choice;
    do{cout<<"\n1 Queue  2 Priority Queue  3 Deque  4 Searching  0 Exit\nChoice: ";if(!(cin>>choice))break;
    if(choice==1){LinkedQueue q;for(int i=0;i<N;i++)q.enqueue(records[i]);cout<<"Initial queue:\n";q.display();
        for(int i=0;i<3;i++){q.dequeue();q.status();}q.front();}
    else if(choice==2){PriorityQueue q;for(int i=0;i<N;i++){q.insert(records[i]);cout<<"After inserting "<<records[i].id<<":\n";q.display();}cout<<"Serving order:\n";q.serveAll();}
    else if(choice==3){DequeList d;for(int i=0;i<N;i++)d.insertRear(records[i]);Record vip={"2399","VIP Customer","Family Meal",1};d.insertFront(vip);cout<<"After VIP insertion:\n";d.display();d.deleteRear();d.deleteFront();d.insertFront(records[0]);d.insertRear(vip);d.display();}
    else if(choice==4){cout<<"Linear search existing 2302:\n";linearSearch("2302");cout<<"Linear search missing 2300:\n";linearSearch("2300");cout<<"Binary search existing 2302:\n";binarySearch("2302");cout<<"Binary search missing 2300:\n";binarySearch("2300");}
    }while(choice!=0);return 0;}
