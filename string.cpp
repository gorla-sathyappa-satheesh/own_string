#include<iostream>
#include<cctype>
using namespace std;
class String
{
	private:
		char *str;
		int length()
		{
			int i=0;
			while(str[i]!='\0')
				i++;
			return i;
		}
		int compare(String &t)
		{
			int i=0;
			while(str[i]!='\0' && t.str[i]!='\0')
			{
				if(str[i] < t.str[i])
					return -1;
				if(str[i] > t.str[i])
					return 1;
				i++;
			}
			if(str[i]=='\0'&&t.str[i]=='\0')
				return 0;
			if(str[i]=='\0')
				return -1;
			return 1;
		}
	public:
		String()
		{
			str=new char[1];
			str[0]='\0';
		}
		String(const char *p)
		{
			int i=0;
			while(p[i]!='\0')
				i++;
			str=new char[i+1];
			for(int j=0;j<=i;j++)
				str[j]=p[j];
		}
		String(String &t)
		{
			int i=0;
			while(t.str[i]!='\0')
				i++;
			str=new char[i+1];
			for(int j=0;j<=i;j++)
				str[j]=t.str[j];
		}
		String(String&& t)
		{
			str=t.str;
			t.str=nullptr;
		}
		String operator =(String t)
		{
			if(this!=&t)
			{
				int i=0;
				while(t.str[i]!='\0')
					i++;
				char *temp=new char[i+1];
				for(int j=0;j<=i;j++)
					temp[j]=t.str[j];
				delete []str;
				str=temp;
			}
			return *this;
		}
		String operator+(String &t)
		{
			int i=length();
			int j=t.length();
			String result;
			delete []result.str;
			result.str=new char[i+j+1];
			int k=0;
			for(int a=0;a<i;a++)
				result.str[k++]=str[a];
			for(int b=0;b<j;b++)
				result.str[k++]=t.str[b];
			result.str[k]='\0';
			return result;
		}
		char& operator[](int index)
		{
			return str[index];
		}
		friend ostream& operator<<(ostream &,String &);
		friend istream& operator>>(istream &,String &);
		bool operator>(String &t)
		{
			return compare(t)>0;
		}
		bool operator<(String &t)
		{
			return compare(t)<0;
		}
		bool operator>=(String &t)
		{
			return compare(t)>=0;
		}
		bool operator<=(String &t)
		{
			return compare(t)<=0;
		}
		bool operator==(String &t)
		{
			return compare(t)==0;
		}
		bool operator!=(String &t)
		{
			return compare(t)!=0;
		}
		friend String& strcpy(String &,const String &);
		friend String& strncpy(String &,const String &,int);
		friend int strcmp(const String &,const String &);
		friend int strncmp(const String &,const String &,int);
		friend String& strcat(String &,const String &);
		friend String& strncat(String &,const String &,int);
		friend String& strrev(String &);
		friend String& strupr(String &);
		friend String& strlwr(String &);
		friend char* strchr(String &,char);
		friend char* strrchr(String &,char);
		friend char* strstr(String &,const char *);
		friend int strlen(const String &);

		~String()
		{
			delete []str;
		}
};
ostream& operator<<(ostream &out,String &s)
{
	out<<s.str;
	return out;
}
istream& operator>>(istream &in,String &s)
{
	in>>ws;
	int size=16;
	int i=0;
	char *temp=new char[size];
	char ch;
	while(in.get(ch) && !isspace((unsigned char)ch))
	{
		if(i==size-1)
		{
			size=size*2;
			char *newtemp=new char[size];
			for(int j=0;j<i;j++)
				newtemp[j]=temp[j];
			delete []temp;
			temp=newtemp;
		}
		temp[i++]=ch;
	}
	temp[i]='\0';
	delete []s.str;
	s.str=temp;
	return in;
}
String& strcpy(String &s2,const String &s1)
{
	int i=0;
	while(s1.str[i]!='\0')
		i++;
	char *temp=new char[i+1];
	for(int j=0;j<=i;j++)
		temp[j]=s1.str[j];
	delete []s2.str;
	s2.str=temp;
	return s2;
}

String& strncpy(String &s2,const String &s1,int n)
{
	if(n<0)
		n=0;
	int i=0;
	while(i<n && s1.str[i]!='\0')
		i++;
	char *temp=new char[i+1];
	for(int j=0;j<i;j++)
		temp[j]=s1.str[j];
	temp[i]='\0';
	delete []s2.str;
	s2.str=temp;
	return s2;
}

int strcmp(const String &s2,const String &s1)
{
	int i=0;
	while(s2.str[i]==s1.str[i])
	{
		if(s1.str[i]=='\0')
			return 0;
		i++;
	}
	return s2.str[i]-s1.str[i];
}
int strncmp(const String &s2,const String &s1,int n)
{
	if(n<0)
		n=0;
	int i=0;
	while(i<n && s2.str[i]==s1.str[i])
	{
		if(s1.str[i]=='\0')
			return 0;
		i++;
	}
	if(i==n)
		return 0;
	return s2.str[i]-s1.str[i];
}
String& strcat(String &s2,const String &s1)
{
	int i=0,j=0;
	while(s2.str[i]!='\0')
		i++;
	while(s1.str[j]!='\0')
		j++;
	char *temp=new char[i+j+1];
	int k=0;
	for(int a=0;a<i;a++)
		temp[k++]=s2.str[a];
	for(int b=0;b<j;b++)
		temp[k++]=s1.str[b];
	temp[k]='\0';
	delete []s2.str;
	s2.str=temp;
	return s2;
}

String& strncat(String &s2,const String &s1,int n)
{
	if(n<0)
		n=0;
	int i=0,j=0;
	while(s2.str[i]!='\0')
		i++;
	while(j<n && s1.str[j]!='\0')
		j++;
	char *temp=new char[i+j+1];
	int k=0;
	for(int a=0;a<i;a++)
		temp[k++]=s2.str[a];
	for(int b=0;b<j;b++)
		temp[k++]=s1.str[b];
	temp[k]='\0';
	delete []s2.str;
	s2.str=temp;
	return s2;
}

String& strrev(String &s1)
{
	int i=0;
	while(s1.str[i]!='\0')
		i++;
	int start=0;
	int end=i-1;
	while(start<end)
	{
		char temp=s1.str[start];
		s1.str[start]=s1.str[end];
		s1.str[end]=temp;
		start++;
		end--;
	}
	return s1;
}

String& strupr(String &s1)
{
	int i=0;
	while(s1.str[i]!='\0')
	{
		if(s1.str[i]>='a' && s1.str[i]<='z')
			s1.str[i]=s1.str[i]-32;
		i++;
	}
	return s1;
}

String& strlwr(String &s1)
{
	int i=0;
	while(s1.str[i]!='\0')
	{
		if(s1.str[i]>='A' && s1.str[i]<='Z')
			s1.str[i]=s1.str[i]+32;
		i++;
	}
	return s1;
}

char* strchr(String &s1,char ch)
{
	int i=0;
	while(s1.str[i]!='\0')
	{
		if(s1.str[i]==ch)
			return &s1.str[i];
		i++;
	}
	if(ch=='\0')
		return &s1.str[i];
	return 0;
}

char* strrchr(String &s1,char ch)
{
	int i=0;
	int last=-1;
	while(s1.str[i]!='\0')
	{
		if(s1.str[i]==ch)
			last=i;
		i++;
	}
	if(ch=='\0')
		return &s1.str[i];
	if(last==-1)
		return 0;
	return &s1.str[last];
}

char* strstr(String &s1,const char *sub)
{
	if(sub[0]=='\0')
		return s1.str;
	for(int i=0;s1.str[i]!='\0';i++)
	{
		int j=0;
		while(s1.str[i+j]==sub[j] && sub[j]!='\0')
		{
			j++;
		}
		if(sub[j]=='\0')
			return &s1.str[i];
	}
	return 0;
}

int strlen(const String &s1)
{
	int i=0;
	while(s1.str[i]!='\0')
		i++;
	return i;
}

int main()
{
	String s1("Vector");
	String s2("India");
	String s3;
	String s4(s1);

	cout<<endl<<"\033[31m---------EXTRACTION OPERATOR----------\033[0m"<<endl;
	cout<<"s1     : "<<s1<<endl;
	cout<<"s2     : "<<s2<<endl;
	cout<<"default: "<<s3<<endl;
	cout<<"copy   : "<<s4<<endl;

	cout<<endl<<"\033[31m---------ASSIGNMENT OPERATOR----------\033[0m"<<endl;
	s3=s2;
	cout<<"s3: "<<s3<<endl;

	cout<<endl<<"\033[31m---------ADDITION OPERATOR----------\033[0m"<<endl;
	String s5=s1+s2;
	cout<<"s1+s2: "<<s5<<endl;

	cout<<endl<<"\033[31m---------SUBSCRIPT OPERATOR----------\033[0m"<<endl;
	cout<<"s1[1]: "<<s1[1]<<endl;
	s1[0]='v';
	cout<<"modified s1: "<<s1<<endl;

	cout<<endl<<"\033[31m---------INPUT OPERATOR----------\033[0m"<<endl;
	String input;
	cout<<"enter a word: ";
	cin>>input;
	cout<<"input: "<<input<<endl;

	cout<<endl<<"\033[31m---------COMPARISON OPERATOR----------\033[0m"<<endl;
	String a("Apple");
	String b("Banana");
	String c("Apple");
	cout<<"a>b  : "<<(a>b)<<endl;
	cout<<"a<b  : "<<(a<b)<<endl;
	cout<<"a>=c : "<<(a>=c)<<endl;
	cout<<"a<=c : "<<(a<=c)<<endl;
	cout<<"a==c : "<<(a==c)<<endl;
	cout<<"a!=b : "<<(a!=b)<<endl;

	cout<<endl<<"\033[31m---------STRCPY----------\033[0m"<<endl;
	String x("Original");
	String y("Copy");
	strcpy(x,y);
	cout<<"x: "<<x<<endl;

	cout<<endl<<"\033[31m---------STRNCPY----------\033[0m"<<endl;
	String p("ABCDEFG");
	String q;
	strncpy(q,p,3);
	cout<<"q: "<<q<<endl;

	cout<<endl<<"\033[31m---------STRCMP----------\033[0m"<<endl;
	cout<<strcmp(a,b)<<endl;

	cout<<endl<<"\033[31m---------STRNCMP----------\033[0m"<<endl;
	cout<<strncmp(a,c,3)<<endl;

	cout<<endl<<"\033[31m---------STRCAT----------\033[0m"<<endl;
	String cat1("Hello");
	String cat2("World");
	strcat(cat1,cat2);
	cout<<cat1<<endl;

	cout<<endl<<"\033[31m---------STRNCAT----------\033[0m"<<endl;
	String ncat1("Hello");
	String ncat2("World");
	strncat(ncat1,ncat2,3);
	cout<<ncat1<<endl;

	cout<<endl<<"\033[31m---------STRREV----------\033[0m"<<endl;
	String rev("Vector");
	strrev(rev);
	cout<<rev<<endl;

	cout<<endl<<"\033[31m---------STR UPPER----------\033[0m"<<endl;
	String upper("vector india");
	strupr(upper);
	cout<<upper<<endl;

	cout<<endl<<"\033[31m---------STR LOWER----------\033[0m"<<endl;
	String lower("VECTOR INDIA");
	strlwr(lower);
	cout<<lower<<endl;

	cout<<endl<<"\033[31m---------STRCHR----------\033[0m"<<endl;
	String chstr("programming");
	char *pos=strchr(chstr,'g');
	if(pos!=0)
		cout<<"Found: "<<pos<<endl;
	else
		cout<<"Not found\n";

	cout<<endl<<"\033[31m---------STRRCHR----------\033[0m"<<endl;
	pos=strrchr(chstr,'g');
	if(pos!=0)
		cout<<"Found: "<<pos<<endl;
	else
		cout<<"Not found\n";

	cout<<endl<<"\033[31m---------STRSTR----------\033[0m"<<endl;
	String mainstr("Vector India Bangalore");
	char *sub=strstr(mainstr,"India");
	if(sub!=0)
		cout<<"Found: "<<sub<<endl;
	else
		cout<<"Not found\n";

	cout<<endl<<"\033[31m---------STRLEN----------\033[0m"<<endl;
	String lenstr("Hello");
	cout<<"Length: "<<strlen(lenstr)<<endl;

	return 0;
}

