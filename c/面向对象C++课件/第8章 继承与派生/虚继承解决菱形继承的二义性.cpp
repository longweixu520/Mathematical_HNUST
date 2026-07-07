//虚继承，解决菱形继承的二义性， 
#include <iostream>
using namespace std;
class A{
public:
	A(int n):x(n){	cout<<"AAAA"<<x<<','<<endl;	}
	int x;   
};
class B:virtual public A{
public:
	B(int a,int b):A(a),y(b){cout<<"BBBB"<<x<<','<<y<<endl;	}
	int y;   
};
class C:virtual public A{
public:
	C(int a,int b):A(a),z(b){cout<<"CCCC"<<x<<','<<z<<endl;	}
	int z;   
};
class D:public B, public C{
public:
	D(int a,int b,int c,int d):A(a),B(b,b),C(c,c),w(d){
		cout<<"DDDD"<<x<<','<<y<<','<<z<<','<<w<<endl;
	}
	int w;   
};
int main(){
	D T(1,2,3,4); 
	getchar();
}
