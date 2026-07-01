#include<cstdlib>
#include<iostream>
#include<sstream>
#include<cstring>
#include"json.hpp"
#include<fstream>
using namespace std;
using json =nlohmann::json;
int info();
int api();
string cit;
int main()
{
	int sc, ex=0;
	
	do
	{
	system("cls");
	cout<<"\nBenvenuti a STAZIONE METEO, selezionare una delle seguenti opzioni:\n1) Meteo Roma\n2) Meteo Milano\n3) Meteo Napoli\n4) Meteo Torino\n5) Meteo Palermo\n6) Informazioni dati\n7) Esci\n";
	cin>>sc;
	while(sc<1 || sc>7)
	{
		system("cls");
		cout<<"\nERRORE, selezionare una delle seguenti opzioni:\n1) Meteo Roma\n2) Meteo Milano\n3) Meteo Napoli\n4) Meteo Torino\n5) Meteo Palermo\n6) Informazioni dati\n7) Esci\n";
		cin>>sc;
	}
	switch (sc)
	{
		case 1:
			cit="Roma";
			api();
			break;
		case 2:
		cit="Milano";
		api();
		break;
		case 3:	
		cit="Napoli";
		api();
		break;
		case 4:
			cit="Torino";
			api();
			break;
			case 5:
				cit="Palermo";
				api();
				break;
				case 6:
					info();
					break;
					case 7:
					ex=1;
					break;	
	}
	
}
while(ex==0);
system("cls");
cout<<"\nArrivederci!";
return 0;	
}
int info()
{
	cout<<"INFORMAZIONI STAZIONE METEO:\n ATTENZIONE, le informazioni riguardanti le condizioni metereologiche attuali e dei giorni a venire non provengono da questo dispositivo\ne nemmeno sono casuali (anche se questo non garantisce che siano sempre corrette).\n Pertanto tutte le informazioni sono prese da: WeatherAPI\n";
	system("PAUSE");
	return 0;
}
int api()
{
	string percorso= "Meteo.txt", invio="curl -s \"http://api.weatherapi.com/v1/forecast.json?key= INSERIRE API &q="+cit+"&days=3&aqi=no&alerts=no&lang=it\" -o "+percorso;
	system(invio.c_str());
	ifstream risultato(percorso);
	json dati;
	risultato>>dati;
	risultato.close();
	if(dati.contains("current") && dati.contains("forecast"))
    {
    	string datiat=dati["location"]["name"], condat=dati["current"]["condition"]["text"];
    	float ta=dati["current"]["temp_c"], ua=dati["current"]["humidity"];
        system("cls");
        cout<<"METEO ATTUALE A "<<datiat<<"\n";
        cout<<"In generale "<<condat<<"\n ";
        cout<<"con temperatura media a "<<ta<<" C\n ";
        cout<<"e umidita' al "<<ua<<"%\n";
        cout<<"\n";
		cout<<"PREVISIONI PROSSIMI GIORNI\n";
        float somma=0;
        int gp=3,i=0;

        for (i;i<gp;i++) 
		{
            string data=dati["forecast"]["forecastday"][i]["date"];
            float maxt=dati["forecast"]["forecastday"][i]["day"]["maxtemp_c"];
            float mint=dati["forecast"]["forecastday"][i]["day"]["mintemp_c"];
            string cond=dati["forecast"]["forecastday"][i]["day"]["condition"]["text"];
			int cm=(maxt+mint)/2;
			somma=somma+cm;
			cout<<"Data: " <<data<<"\nIn generale "<<cond<<",\n";
            cout<<"temperature massime a "<<maxt <<" C, con minime di "<< mint<<" C\n ";
            cout<<"In media "<<cm<<" C.\n\n";
        }
        float mm=somma/gp;
        cout<<"MEDIA TEMPERATURE DEI PROSSIMI 3 GIORNI:"<<mm<<" C.\n";
    }
    else
    {
        cout<<"\nErrore: dati meteo non disponibili o chiave API fuori uso\n";
    }

    system("PAUSE");
	system("cls");

return 0;
}