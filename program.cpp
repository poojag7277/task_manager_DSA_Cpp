#include<iostream>
#include<algorithm>
using namespace std;
#define SIZE 5
#define STACK_SIZE 5

struct node{
    int id;
    node *next;
    string name;
    int priority;
};
node *head=NULL;
node *newnode;



node *queue[SIZE];
int front=-1,rear=-1;

node *stack[STACK_SIZE];
int top = -1;

void createNode(){
    newnode=new node;
    cout<<"Enter Task ID: ";
    cin>>newnode->id;

    cin.ignore();//cin reads until whitespace, so I used getline to allow multi-word task names and handled buffer using cin.ignore()â€
    cout<<"Enter Task Name: ";
    getline(cin,newnode->name);

    cout<<"Enter Priority: ";
    cin>>newnode->priority;

    newnode->next=NULL;
}


void enqueue() {
    if(front == (rear + 1) % SIZE) {
        return;
    }
    if(front == -1) {
        front = rear = 0;
    } else {
        rear = (rear + 1) % SIZE;
    }
    queue[rear] = newnode;
}

void push(node *temp) {
    if(top == STACK_SIZE - 1) {
        cout << "Stack overflow\n";
        return;
    }

    stack[++top] = temp;
    
}

void removeFromStack(node* target) {
    for(int i = 0; i <= top; i++) {
        if(stack[i] == target) {
            for(int j = i; j < top; j++) {
                stack[j] = stack[j+1];
            }
            top--;
            break;
        }
    }
}

//Insert task
void insertTask(){ 
    if((rear + 1) % SIZE == front) {
        cout << "Queue is full. Cannot add task.\n";
        return;
    }
    createNode();
//temp->next=head;(insert at begin)
    newnode->next=head;
    head=newnode;

    push(newnode);

    enqueue();
    cout << "Task added to queue\n";
}

//display tasks
void displayTasks() {
    node *temp = head;

    if(temp == NULL) {
        cout << "No tasks available\n";
        return;
    }
    int count = 1;
    while(temp != NULL) {
        cout << count << ". ";
        cout << "ID: " << temp->id << " ";
        cout << "Name: " << temp->name << " ";
        cout << "Priority: " << temp->priority << endl;
        temp = temp->next;
        count++;
    }
}


void dequeue() {
    if(front == -1) {
        cout << "Queue is empty\n";
        return;
    }

    node *target = queue[front];
//target is temp2
    cout << "Removing Task: " << target->name << endl;
//removing link from LL
    if(head == target) {
        head = head->next;
    } else {
        node *temp = head;

        while(temp->next != NULL && temp->next != target) {
            temp = temp->next;
        }
        if(temp->next == target) {
            temp->next = target->next;
        }
    }
	removeFromStack(target);
	delete target;
    if(front == rear) {
        front = rear = -1;
    } else {
        front = (front + 1) % SIZE;
    }
}

node *pop() {
    if(top == -1) {
        cout << "Nothing to undo\n";
        return NULL;
    }

    return stack[top--];
}

void undo() {
    node* target = pop();

    if(target == NULL)
        return;

    cout << "Undoing Task: " << target->name << endl;

    //REMOVE FROM LINKED LIST
    if(head == target) {
        head = head->next;
    } else {
        node* temp = head;

        while(temp != NULL && temp->next != target) {
            temp = temp->next;
        }

        if(temp != NULL && temp->next == target) {
            temp->next = target->next;
        }
    }
    delete target;
    front = rear = -1;

    node* temp = head;

    while(temp != NULL) {
        newnode = temp;
        enqueue();
        temp = temp->next;
    }
}

void sortByPriority() {
    if(head == NULL) {
        cout << "No tasks to sort\n";
        return;
    }

    node *i;
    node *j;

    for(i = head; i != NULL; i = i->next) {
        for(j = i->next; j != NULL; j = j->next) {

            // change > to < if you want reverse order
            if(i->priority < j->priority) {

                // swap data
                swap(i->id, j->id);
                swap(i->name, j->name);
                swap(i->priority, j->priority);
            }
        }
    }
    cout << "Tasks sorted by priority\n";
}

void deleteByPosition() {
    int pos;
    cout << "Enter task number to delete: ";
    cin >> pos;

    if(head == NULL) {
        cout << "No tasks available\n";
        return;
    }

    node *target = NULL;

    if(pos == 1) {
        target = head;
        head = head->next;
    } else {
        node *temp = head;
        int count = 1;

        while(temp != NULL && count < pos - 1) {
            temp = temp->next;
            count++;
        }

        if(temp == NULL || temp->next == NULL) {
            cout << "Invalid position\n";
            return;
        }

        target = temp->next;
        temp->next = target->next;
    }

    front = rear = -1;

    node* temp2 = head;
    while(temp2 != NULL) {
        newnode = temp2;
        enqueue();
        temp2 = temp2->next;
    }

    removeFromStack(target);
	delete target;
    cout << "Task deleted successfully\n";
}

int main(){
    int choice,ch;

    do{
        cout<<"\n1. Insert Task\n2. Display Tasks\n3. Delete Task\n4. Undo\n5. Sort by Priority\n6. Exit\n";
        cout<<"Enter choice: ";
        cin>>choice;

        switch(choice){
            case 1:
                insertTask();
                break;
            case 2:
                displayTasks();
                break;
            case 3:
            	cout<<"Do you want to delete first element or delete a task:Choose one\n1.Delete last element \n2.Delete Element Number\n";
                cin>>ch;
                if(ch==1)
				dequeue();
				else
				deleteByPosition();
                break;
            case 4:
                undo();
                break;
            case 5:
                sortByPriority();
                break;
            case 6:
                cout << "Exiting\n";
                break;    
            default:
                cout << "Invalid choice\n";
        }
    } while(choice!=6);
    return 0;
}
