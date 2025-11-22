#include<bits/stdc++.h>
using namespace std;
#define append push_back
int system(string s){
//	cout<<"[command] "<<s<<endl;
	return system(s.c_str());
}
string systeml(string s){
	system((s+" > .tempfile").c_str());
	ifstream fin(".tempfile");
	string result;
	getline(fin,result);
	fin.close();
	system("rm .tempfile");
	return result;
}
string getName(string s){
	string result="";
	for(int i=0;i<s.size();i++){
		if(s[i]>='0'&&s[i]<='9'){
			return result;
		}
		result+=s[i];
	}
	return result;
}
string noex(string s){
	for(int i=0;i<s.size();i++){
		if(s[i]=='_'){
			string result="";
			for(int j=i+1;j<s.size();j++){
				result+=s[j];
			}
			return result;
		}
	}
	return s;
}
int strToInt(string s){
	int result=0;
	for(int i=0;i<s.size();i++){
		result=result*10+s[i]-'0';
	}
	return result;
}
////////////////////////////////////////////////////////////////////
//                          自定义设置                            //
////////////////////////////////////////////////////////////////////
const string TestDataDir="~/下载/";
const string TestDataNm1="download_";
const string TestDataNm2=".zip";
const string Command="--std=c++11 -DLOCAL_CHECK";
////////////////////////////////////////////////////////////////////
int n;
string pid[100];
string zipFilesFrom[100];
string zipFilesTo[100];
string dataTo[100];
string name[100];
int num[100];
string code[100];
string run[100];
string MainDir=to_string(time(0));
string WorkDir;
void check(int id);
int main(){/*
	MainDir="DebugDir";
	n=4;
	pid[1]="3420";
	pid[2]="3422";
	pid[3]="3423";
	pid[4]="3421";
	WorkDir="1122";*/
	system("mkdir "+MainDir+" >> .checker.output 2>>.checker.log");
	cout<<"\e[36mMainDir : "<<MainDir<<"\e[36m"<<endl;
	cout<<"\e[33mWorkDir> \e[0m";
	cin>>WorkDir;
	cout<<"\e[33mNum of problems> \e[0m";
	cin>>n;
	for(int i=1;i<=n;i++){
		cout<<"\e[33mPID of T"<<i<<"> \e[0m";
		cin>>pid[i];
	}
	cout<<"\e[36m";
	for(int i=1;i<=n;i++){
		if(pid[i]=="skip"){
			continue;
		}
		zipFilesFrom[i]=TestDataDir+TestDataNm1+pid[i]+TestDataNm2;
		zipFilesTo[i]="./"+MainDir+"/"+pid[i]+".zip";
		cout<<"T"<<i<<" : "<<zipFilesFrom[i]<<" -> "<<zipFilesTo[i]<<endl;
		system("cp "+zipFilesFrom[i]+" "+zipFilesTo[i]+" >> .checker.output 2>>.checker.log");
	}
	for(int i=1;i<=n;i++){
		if(pid[i]=="skip"){
			continue;
		}
		dataTo[i]="./"+MainDir+"/"+pid[i]+"/";
		cout<<"T"<<i<<" : "<<zipFilesTo[i]<<" -> "<<dataTo[i]<<endl;
		system("mkdir "+dataTo[i]+" >> .checker.output 2>>.checker.log");
		system("unzip -o "+zipFilesTo[i]+" -d "+dataTo[i]+" >> .checker.output 2>>.checker.log");
	}
	cout<<"\e[32mUnzip OK!\e[36m"<<endl;
	for(int i=1;i<=n;i++){
		if(pid[i]=="skip"){
			continue;
		}
		string firstFile=systeml("ls "+dataTo[i]+" | head -n 1");
		name[i]=getName(firstFile);
		num[i]=strToInt(systeml("find "+dataTo[i]+" -maxdepth 1 -name \"*.in\" -type f | wc -l"));
		cout<<"T"<<i<<" : "<<name[i]<<" ("<<num[i]<<")"<<endl;
	}
	for(int i=1;i<=n;i++){
		if(pid[i]=="skip"){
			continue;
		}
		code[i]=WorkDir+"/"+noex(name[i])+"/"+noex(name[i])+".cpp";
		run[i]=MainDir+"/"+pid[i]+"/"+noex(name[i]);
		cout<<"T"<<i<<" : "<<code[i]<<" , "<<run[i]<<endl;
	}
	cout<<"\e[0m";
	while(1){
		string tmp;
		cout<<"\e[33mCheck problems> \e[0m";
		cin>>tmp;
		vector<int>chList;
		for(int i=0;i<tmp.size();i++){
			if('0'<=tmp[i]&&tmp[i]<='9'){
				chList.append(tmp[i]-'0');
			}
		}
		for(auto i:chList){
			check(i);
		}
	}
	return 0;
}
void check(int id){
	if(system("g++ "+code[id]+" -o "+run[id]+" "+Command)){
		cout<<"CE!"<<endl;
	}
	else{
		for(int i=1;i<=num[id];i++){
			string nowFile=dataTo[id]+name[id]+to_string(i);
			system(run[id]+"<"+nowFile+".in >"+nowFile+".myout 2>>.code.log");
//			if(system("cmp -b "+nowFile+".out "+nowFile+".myout")){
//			if(system("diff <(sed 's/[[:space:]]*$//' "+nowFile+".out) <(sed 's/[[:space:]]*$//' "+nowFile+".myout)")){
			if(system("diff -w "+nowFile+".out "+nowFile+".myout >>.diff.output 2>>.diff.log")){
				cout<<"\e[31m"<<noex(name[id])<<" #"<<i<<" WA!\e[0m"<<endl;
			}
			else{
				cout<<"\e[32m"<<noex(name[id])<<" #"<<i<<" AC!\e[0m"<<endl;
			}
		}
		cout<<endl;
	}
	system("rm "+run[id]+" >> .checker.output 2>>.checker.log");
}
