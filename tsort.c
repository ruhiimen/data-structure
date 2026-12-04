#define SIZE 10
#include<stdio.h>
#include<stdlib.h>
struct node
{
int data;
int status;
struct node *next,*point;
};
struct topsort
{
int n;
struct topsort *next;
};

struct node *q[10];
int front=0,rear=0;
struct node *g=0;
struct topsort *tsort=0;

//function to add a vertex
void addvertex(int n)
{
struct node*t=(struct node*)malloc(sizeof (struct node));
t->data=n;
t->point=0;
t->next=g;
g=t;
}

//function to find vertex node address of a vertex
struct node *find(int n)
{
struct node *t=g;
while(t!=0 && t->data!=n)
t=t->next;
return t;
}
//function to add an edge
void addedge(int u,int v)
{
struct node*v1,*v2,*t;
v1=find(u);
v2=find(v);
t=(struct node*)malloc(sizeof (struct node));
t->next=v1->point;
v1->point=t;
t->point=v2;
return;
}

//function to print a graph
void printgraph()
{
struct node *t1,*t2,*t3;
printf("\n vertex \t Edge list\n");
t1=g;
while(t1!=0)
{
printf("\n \t %d -> \t",t1->data);
t2=t1->point;
while(t2!=0)
{
t3=t2->point;
printf(" %d , ",t3->data);
t2=t2->next;
}
t1=t1->next;
}}

//inserting node in topological order list at begining
void topsorting(int n)
{
struct topsort *z=(struct topsort*)malloc(sizeof (struct topsort));
z->n=n;
z->next=tsort;
tsort=z;
}

//printing topological order list
void topsortout()
{
while(tsort!=0)
{
printf(" %d , ",tsort->n);
tsort=tsort->next;
}}

//DFS-VISIt
void dfs_visit(struct node*u)
{
struct node*t,*t1;
u->status=1;
printf(" %d , ",u->data);
t=u->point;
while(t!=0)
{
t1=t->point;
if(t1->status==0)
dfs_visit(t1);
t=t->next;
}
topsorting(u->data);
return;
}

//DFS search
void dfs(struct node *g1)
{
struct node *t=g;
while(t!=0)
{
t->status=0;
t=t->next;
}
dfs_visit(g1);
}

//enqueue operation
void enque(struct node *s)
{
int r1=rear;
r1=(r1+1)%SIZE;
if(front==r1)
{
printf("Q Full");
exit(1);
}
rear=r1;
q[rear]=s;
}

//empty queue to test queue is empty or not
int emptyq()
{
if (front==rear)
return 1;
else
return 0;
}

//deque operation
struct node* deque()
{
if(emptyq())
{
printf("Empty Q");
exit(2);
}
front=(front+1)%SIZE;
return q[front];
}

//BFS
void bfs(struct node *s)
{
struct node *t=g,*t1,*u;
while(t!=0)
{
t->status=0;
t=t->next;
}
s->status=1;
printf(" %d , ",s->data);
enque(s);
while(!emptyq())
{
u=deque();
t=u->point;
while(t!=0)
{
t1=t->point;
if(t1->status==0)
{
printf(" %d , ",t1->data);
t1->status=1;
enque(t1);
}
t=t->next;
}}}

//main function to demonstrate graph search and topolgical sort
int main()
{
addvertex(1);
addvertex(2);
addvertex(3);
addvertex(4);
addvertex(5);

addedge(1,2);
addedge(2,1);

addedge(1,3);
addedge(3,1);

addedge(2,3);
addedge(3,2);

addedge(2,4);
addedge(4,2);

addedge(4,3);
addedge(3,4);

addedge(4,5);
addedge(5,4);

addedge(3,5);
addedge(5,3);

addedge(2,5);
addedge(5,2);

printf("\n The graph is: \n");
printgraph(g);
printf("\n DFS traverse:");
dfs(find(1));
printf("\n BFS traverse:");
bfs(find(1));
printf("\n Topological sort order is:");
topsortout();
printf("\n");
}
