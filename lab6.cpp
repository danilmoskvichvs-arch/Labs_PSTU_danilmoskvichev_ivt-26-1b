#include <iostream>
#include <cstring>
#include <cstdio>
#include <clocale>
using namespace std;
int main()
{
system("chcp 65001 > nul");
char str[256];
cout<<"Введите строку (в конце точка):\n";
gets_s(str,256);
char result[256]="";
int len=strlen(str);
int i=0;
while(i<len)
{
while(i<len&&str[i]==' ')i++;
if(i>=len||str[i]=='.')break;
char word[256];
int wlen=0;
while(i<len&&str[i]!=' '&&str[i]!='.'){word[wlen++]=str[i++];}
word[wlen]='\0';
bool hasLetter=false,hasDigit=false,onlyLettersDigits=true;
for(int k=0;k<wlen;k++)
{
unsigned char c=word[k];
if((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>=192&&c<=255)||c==168||c==184)hasLetter=true;
else if(c>='0'&&c<='9')hasDigit=true;
else onlyLettersDigits=false;
}
if(onlyLettersDigits&&hasLetter&&hasDigit)
{
if(result[0]!='\0')strcat_s(result," ");
strcat_s(result,word);
}
}
cout<<"Результат: "<<result<<endl;
return 0;
}
}
