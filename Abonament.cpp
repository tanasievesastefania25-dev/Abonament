#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include<string>
#include<cstring>
#include<fstream>

using namespace std;

class Abonament{
private:
static int numarAbonamente;
const int idAbonament;
string titular;
int* vizite;
int nrVizite;
float pretLunar;
public:
	//constr fara param 
	Abonament() :idAbonament(numarAbonamente++)
	{
		this->titular="n/a";
		this->vizite=nullptr;
		this->nrVizite=0;
		this->pretLunar=0;
	}
	//cu param 
	Abonament(string titular,int* vizite,int nrVizite,float pretLunar) :idAbonament(numarAbonamente++)
	{
		if (titular.length() > 0)
		{
			this->titular=titular;

	}
		else {
			this->titular = "n/a";
		}
		if (vizite != nullptr && nrVizite > 0)
		{
			this->nrVizite=nrVizite;
			this->vizite=new int[nrVizite];
			for(int i=0;i<nrVizite;i++)
			this->vizite[i]=vizite[i];
		}
		else {
			this->vizite = nullptr;
			this->nrVizite = 0;
		}
		if (pretLunar > 0)
		{
			this->pretLunar=pretLunar;
		}
		else {
			this->pretLunar=0;
		}
	}
	//cpy
	Abonament(const Abonament& a) :idAbonament(numarAbonamente++)
	{
	this->titular=a.titular;
	if (a.vizite != nullptr && a.nrVizite > 0)
	{
	this->nrVizite=a.nrVizite;
	 this->vizite = new int[a.nrVizite];
	for (int i = 0;i < a.nrVizite;i++)
		this->vizite[i] = a.vizite[i];
		}
	else
	{
		this->nrVizite = 0;
		this->vizite = nullptr;
		}
		this->pretLunar=a.pretLunar;
	}
	~Abonament()
	{
		delete[]this->vizite;
	}
	//=
	Abonament& operator=(const Abonament& a)
	{
		if (this == &a)
		{
			return *this;
	}
		delete[]this->vizite;

		this->titular = a.titular;
		if (a.vizite != nullptr && a.nrVizite > 0){
		this->nrVizite = a.nrVizite;
		this->vizite = new int[a.nrVizite];
		for (int i = 0;i < a.nrVizite;i++)
			this->vizite[i] = a.vizite[i];
			}
		else {
			this->vizite=nullptr;
			this->nrVizite=0;
		}
		this->pretLunar = a.pretLunar;
		return *this;
	}
	//getter si setter titular pret si vizite
	string getTitular()const
	{
		return this->titular;

	}
	void setTitular(string titularNou) {
		if (titularNou.length() > 0)
		{
			this->titular=titularNou;
	}
		else {
			this->titular="n/a";
		}
	}
	float getPret()const
	{
		return this->pretLunar;
	}
	void setPret(float pretNou)
	{
		if (pretNou > 0)
		{
			this->pretLunar=pretNou;
		}
		
	}
	int getNrVizite()const
	{
	return this->nrVizite;
	}
	int* getVizite()const
	{
		if(this->vizite==nullptr || this->nrVizite<=0)
		return nullptr;
		int* copie=new int[this->nrVizite];
		for(int i=0;i<nrVizite;i++)
		copie[i]=this->vizite[i];
		return copie;
	}
	void setVizite(int* vizNoi,int nrNou)
	{
		if (vizNoi != nullptr && nrNou > 0)
		{
		delete[]this->vizite;
		this->nrVizite=nrNou;
		this->vizite=new int[nrNou];
		for(int i=0;i<nrNou;i++)
		this->vizite[i]=vizNoi[i];

		}
	}
	friend ostream& operator<<(ostream& out, const Abonament& a)
	{
		out << a.idAbonament << " ; " << a.titular << " ; " << a.pretLunar << " ; " << a.nrVizite;
		for (int i = 0; i < a.nrVizite; i++)
			out << " ; " << a.vizite[i];
		return out;
		}
	friend istream& operator>>(istream& in, Abonament& a)
	{
		in>>ws;
		string titular;
		getline(in,titular);
		if (titular.length() > 0)
		a.titular=titular;
		
		float pret;
		in>>pret;
		if (pret > 0)
		{
		a.pretLunar=pret;

		}
		int nrViz;
		in>>nrViz;
		delete[]a.vizite;
		if (nrViz > 0)
		{
		a.nrVizite=nrViz;
		a.vizite=new int[nrViz];
		for (int i = 0;i < nrViz;i++)
		{
			cout<<"durata vizitei"<<i+1<<":";
			in>>a.vizite[i];
		}
		}
		else {
			a.nrVizite=0;
			a.vizite=nullptr;

		}
		return in;
		

		}
		//op[]
	int operator[](int index)const
	{
		if(this->vizite!=nullptr && index >=0 && index<this->nrVizite)
		return this->vizite[index];
		return -1;
		}
		//cast la int durata totala
	explicit operator int()const
	{
		int suma=0;
		for(int i=0;i<this->nrVizite;i++)
		suma+=this->vizite[i];
		return suma;
		}
		//++ preincrementare fiecare vizita creste cu 5 minute
	Abonament& operator++(){
	for(int i=0;i<this->nrVizite;i++)
	this->vizite[i]+=5;
	return *this;
}
//++ post 
	Abonament operator++(int)
	{
		Abonament copie=*this;
		++(*this);
		return copie;
}
//++ preincrementare return starea veche 
//+ ad o vizita noua 
	/*Abonament& operator+(int durata)const
	{
		numarAbonamente rez(*this);
		int* nou =new int[rez.nrVizite+1];
		for(int i=0;i<rez.nrVizite;i++)
		nou[i]=rez.vizite[i];
		nou[rez.nrVizite]=durata;
		delete[]rez.vizite;
		rez.vizite=nou;
		rez.nrVizite++;
		return rez;
}*/
//+= mareste pret lunar 
	Abonament& operator+=(float valoare )
	{
	if(valoare >0)
	this->pretLunar+=valoare;
	return*this;

}
//== titular nr vizite 
	bool operator==(const Abonament& a)const
	{
		if (this->titular == a.titular && this->nrVizite == a.nrVizite)
		{
			return true;
		}
		else{return false;
		}
}
//! true daca nu exista vizite
	bool operator!()const
	{
		return this->nrVizite==0;
}
//op functie durata medie 
	/*float operator()()const
	{
		if(this->nrVizite==0)
		return 0;
		return (float)*/

		//fisiere text 
	friend ofstream& operator<<(ofstream& f, const Abonament& a)
	{
		f<<a.titular<<endl;
		f<<a.pretLunar<<endl;
		f<<a.nrVizite<<endl;
		for(int i=0;i<a.nrVizite;i++)
		f<<a.vizite[i]<<endl;
		return f;

		}
	friend ifstream& operator>>(ifstream& f, Abonament& a)
	{
		f>>ws;
		getline(f,a.titular);
		f>>a.pretLunar;
		
		int n=0;
		delete[]a.vizite;
		f>>n;
		if (n > 0)
		{
			a.nrVizite=n;
			a.vizite=new int [n];
			for(int i=0;i<n;i++)
			f>>a.vizite[i];
			
		}
		else {
			a.nrVizite = 0;
			a.vizite = nullptr;
		}
		return f;
		}
		//fisiere binare 
	void scriereInFisierBinar(fstream& f)const
	{
	 int a=this->titular.length();
	 f.write((char*)&a,sizeof(a));
	 f.write(this->titular.c_str(),a);
	 f.write((char*)&this->pretLunar,sizeof(this->pretLunar));
	 f.write((char*)&this->nrVizite,sizeof(this->nrVizite));
	 for(int i=0;i<this->nrVizite;i++)
	 f.write((char*)&this->vizite[i],sizeof(int));

		}
	void citireDinFisierBinar(fstream& f)
	{
		int a=0;
		f.read((char*)&a,sizeof(a));
		char* aux=new char[a+1];
		f.read(aux,a);
		aux[a]='\0';
		this->titular = aux;
		delete[]aux;

		f.read((char*)&this->pretLunar,sizeof(this->pretLunar));
		int n=0;
		f.read((char*)&n,sizeof(n));
		delete[]this->vizite;
		if (n > 0)
		{
			this->nrVizite=n;
			this->vizite=new int[n];
			for(int i=0;i<n;i++)
			f.read((char*)&this->vizite[i],sizeof(int));
		}
		else
		{
			this->nrVizite = 0;
			this->vizite = nullptr;
		}

		}

};
int Abonament::numarAbonamente=0;
//mostenireeee
class AbonamentPremium :public Abonament
{
private:
char* servicii;
int nrAntrenamentePersonale;
public:
//fara param 
	AbonamentPremium() :Abonament()
	{
		this->nrAntrenamentePersonale=0;
		this->servicii=new char[strlen("n/a")+1];
		strcpy(this->servicii,"n/a");

}
//cu param 
	AbonamentPremium(string titular,int* vizite,int nrVizite,float pretLunar, const char* servicii,int nrAntrenamentePersonale) :Abonament(titular,vizite,nrVizite,pretLunar)
	{
	if(nrAntrenamentePersonale>0)
	{ 
	this->nrAntrenamentePersonale=nrAntrenamentePersonale;
	}
	else
	{
		this->nrAntrenamentePersonale = 0;
	}
	if(servicii !=nullptr)
	{ 
	this->servicii= new char[strlen(servicii) + 1];
	strcpy(this->servicii, servicii);
	}
	else {
		this->servicii = new char[strlen("n/a") + 1];
		strcpy(this->servicii, "n/a");

	}
	}
	//cpy
	AbonamentPremium(const AbonamentPremium& a) :Abonament(a)
	{
		if (a.nrAntrenamentePersonale > 0)
		{
			this->nrAntrenamentePersonale = a.nrAntrenamentePersonale;
		}
		else
		{
			this->nrAntrenamentePersonale = 0;
		}
		if (a.servicii != nullptr)
		{
			this->servicii = new char[strlen(a.servicii) + 1];
			strcpy(this->servicii, a.servicii);
		}
		else {
			this->servicii = new char[strlen("n/a") + 1];
			strcpy(this->servicii, "n/a");

	}
	}
	~AbonamentPremium()
	{
		delete[]this->servicii;
	}
	//=
	AbonamentPremium& operator=(const AbonamentPremium& a)
	{
		if (this == &a)
		{
			return *this;
		}
		Abonament::operator =(a);
		delete[]this->servicii;
		this->servicii = new char[strlen(a.servicii) + 1];
		strcpy(this->servicii, a.servicii);
		this->nrAntrenamentePersonale = a.nrAntrenamentePersonale;
		return *this;
	}
	//<<
	friend ostream& operator<<(ostream& out, const AbonamentPremium& a)
	{
		out<<(const Abonament&)a;
		out << " ; " << a.servicii << " ; " << a.nrAntrenamentePersonale;
		return out;
	}
	//>>
	friend istream& operator>>(istream& in, AbonamentPremium& a)
	{
		in>>(Abonament& )a;
		
		in >> ws;
		char buffer[200];
		in.getline(buffer, 200);
		if (strlen(buffer) > 0)
		{
			delete[]a.servicii;
			a.servicii=new char[strlen(buffer)+1];
			strcpy(a.servicii,buffer);
		}
		int nr;
		in>>nr;
		if(nr>0)
		a.nrAntrenamentePersonale=nr;
		return in;

	}
	//metoda pretTotal()
	float pretTotal()const
	{
	return this->getPret()+30*this->nrAntrenamentePersonale;
}
//Metoda areServiciu(const char* s) care returnează true dacă șirul
// servicii conține textul s (folosiți strstr).

	/*bool areServiciu(const char* s)const
	{
		if(a==nullptr)return false;
		return strstr(this->servicii,s)!=nullptr;
}*/

//Operatorul ++ (pre-incrementare) care mărește numărul de antrenamente 
// personale cu 1.
	AbonamentPremium& operator++()
	{
	this->nrAntrenamentePersonale++;
	return *this;
}

//Operatorul + care adaugă antrenamente personale
// și returnează un obiect nou.
//	AbonamentPremium operator+(int antrenamente)
//	{
//		if(antrenamente>0)
//		rez.nrAntrenamentePersonale+=antrenamnete;
//		return rez;
//}
 


// fisiere text 
	friend ofstream& operator<<(ofstream& f, const AbonamentPremium& a)
	{
		f<<( const Abonament& )a;
		f<<a.servicii<<endl;
		f<<a.nrAntrenamentePersonale<<endl;
		return f;

}
	friend ifstream& operator>>(ifstream& f, AbonamentPremium& a)
	{
		f>>(Abonament& )a;
		char buffer[200];
		f>>buffer;
		delete[]a.servicii;
		a.servicii=new char[strlen(buffer)+1];
		strcpy(a.servicii,buffer);
		f>>a.nrAntrenamentePersonale;
		return f;
}
//binar
	void scriereInFisierBinar(fstream& f)
	{
		Abonament::scriereInFisierBinar(f);
		int a=strlen(this->servicii);
		f.write((char*)&a,sizeof(a));
		f.write((char*)&this->nrAntrenamentePersonale,sizeof(nrAntrenamentePersonale));



}
	void citireDinFisierBinar(fstream& f)
	{
		Abonament::citireDinFisierBinar(f);
		int a=0;
		f.read((char*)&a,sizeof(a));
		delete[]this->servicii;
		this->servicii=new char[a+1];
		f.read(this->servicii,a);
		this->servicii[a]='\0';
		f.read((char*)&this->nrAntrenamentePersonale,sizeof(this->nrAntrenamentePersonale));
}
};
int main()
{
int v[]={63,30,90};
	Abonament a;
	cout<<a<<endl;
	Abonament a1(" ion popescu",v,3,150);
	cout<<a1<<endl;
	Abonament a2=a1;
	cout<<a2<<endl;
	a1=a2;
	cout<<a1<<endl;
	a2.setTitular("ana pop");
	a2.setPret(120);
	cout<<a2.getTitular()<<endl;
	cout<<a2.getPret()<<endl;
	/*int dNou[30,40];
	a2.setVizite(dNou,2);*/
	cout<<a2[1]<<endl;
	cout<<(int)a2<<endl;
	//Abonament a4=a2+30;
	Abonament a5=a2++;
	cout<<a5<<endl;
	cout<<(a2==a1)<<endl;
	Abonament a6;
	cin>>a1;
	cout<<a1<<endl;

	ofstream foutA("abonament.txt");
	foutA<<a2;
	foutA.close();

	ifstream finA("abonament.txt");
	finA>>a2;
	finA.close();
	cout<<"din text:"<<a2<<endl;
	//binar
	fstream fbA("abonament.bin",ios::binary | ios::out);
	a2.scriereInFisierBinar(fbA);
	fbA.close();
	fstream fcA("abonamnet.bin",ios::binary | ios::in);
	a2.citireDinFisierBinar(fcA);
	fcA.close();
	cout<<"din binar"<<a2<<endl;

	AbonamentPremium p;
	cout<<p<<endl;
	AbonamentPremium p1("Maria Ionescu", v, 3, 200, "sauna,piscina", 4);
	cout << p1 << endl;
	//AbonamentPremium p1 = p;
	p = p1;

	cout<<p1.pretTotal()<<endl;
	++p1;
	
	ofstream foutP("premium.txt");
	foutP<<p;
	foutP.close();
	ifstream finP("premium.txt");
	finP>>p1;
	finP.close();
	cout<< "Din text: " << p1 << endl;
	fstream fbP("premium.bin", ios::binary | ios::out);
	p.scriereInFisierBinar(fbP);
	fbP.close();
	fstream fcP("premium.bin", ios::binary | ios::in);
	p1.citireDinFisierBinar(fcP);
	fcP.close();
	cout << "Din binar: " << p1 << endl;

}


