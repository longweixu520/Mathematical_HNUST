#include<iostream>
using namespace std;
class animal{
public:
 virtual void cry()=0;
}; 
class cat:public animal{
public:
void cry(){ cout<<"ß÷ß÷~~~"<<endl;}
};
class dog:public animal{
public:
void cry(){ cout<<"ÍôÍô~~~"<<endl;}
};
void fun(animal *p){
p->cry();
} 
int main(){
  cat c;
  dog d;  
  fun(&c);
  fun(&d);
}
