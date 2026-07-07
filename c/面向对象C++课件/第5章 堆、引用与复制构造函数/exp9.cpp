//构造函数，复制构造函数，转换构造函数，成员函数，一般函数举例
#include<iostream>
using namespace std;
class Complex{
      int x, y;
   public:
      Complex(int a,int b):x(a),y(b){}
      Complex():x(0),y(0){}
      Complex(Complex &p){ x=p.x; y=p.y;  }
      void show(){cout<<x<<" , "<<y<<"i"<<endl;	  }
      Complex(int a){ x=0; y=a;	  }
      int getx(){ return x;	  }
      int gety(){ return y;	  }
      void add(Complex A){      	
		  x=x+A.x ;  y=y+A.y;		
	  }
};
Complex add1(Complex A,Complex B){	
	int a,b;
	a=A.getx()+B.getx();	b=A.gety()+B.gety();
	Complex T(a,b);
	return T;
};
int main(){
  Complex c1(3,5);   //用3+5i初始化c1
  Complex c2(6);     //用0+6i初始化c2
  c1.add(c2);        //将c1与c2相加，结果保存在c1中
  c1.show();        //输出c1(结果为：3+11i)
  Complex c3;
  c3=add1(c1,c2);     //定义普通函数 add1()实现两个复数相加  
  c3.show();         //输出c3(结果为：3+17i)
}
/*
注意：
1、不能写带默认参数的构造函数，它会与转换构造函数矛盾，重载出错
2、注意add函数的调用格式为：c1.add(c2);  因此add不能有返回值
3、add1是普通函数，在类外来写的，形式参数与返回值均不能访问私有成员
*/