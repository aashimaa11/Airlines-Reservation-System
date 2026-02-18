#include<iostream>
#include<fstream>
#include<windows.h>
#include<sstream>
using namespace std;

class Airline{
    private:
    string flight, des, dep;  //des=destination, dep=departure
    int seats;

    public:
    Airline(string flight1, string des1, string dep1, int seats1){
        flight=flight1;
        des=des1;
        dep=dep1;
        seats=seats1;
    }

    string getflight(){
        return flight;
    }

    string getdes(){
        return des;
    }

    string getdep(){
        return dep;
    }

    int getseats(){
        return seats;
    }

    void update(string flight){
        ifstream in("flight.txt");
        ofstream out("flight_temp.txt");

        string line;
        while(getline(in,line)){
        int pos=line.find(flight);
        if(pos!=string::npos){
            int current = seats-1;
            seats=current;
            stringstream ss;
            ss<<current;
            string strcurrent=ss.str();

            int seatpos=line.find_last_of(':');
            line.replace(seatpos+2, string::npos, strcurrent);
        }
            out<<line<<endl;
    }
    out.close();
    in.close();
    remove("flight.txt");
    rename("flight_temp.txt", "flight.txt");
    cout<<"seat reserved successfully!"<<endl;
}
};

void display(){
    ifstream in("flight.txt");
    if(!in) cout<<"error: file cannot open";
    else{
        string line;
        while(getline(in,line)){
            cout<<line<<endl;
        }
    }
}

int main(){
    Airline flight1("F101","UAE", "england", 50);
    Airline flight2("F102", "UAE", "USA", 40);
    Airline flight3("F103", "UAE", "canada", 2);

    ofstream out("flight.txt");
    if(!out){
        cout<<"error: file cannot open";
    }
    else{
        out<<flight1.getflight()<<" : "<<flight1.getdes()<<" : "<<flight1.getdep()<<" : "<<
        flight1.getseats()<<endl;
        out<<flight2.getflight()<<" : "<<flight2.getdes()<<" : "<<flight2.getdep()<<" : "<<
        flight2.getseats()<<endl;
        out<<flight3.getflight()<<" : "<<flight3.getdes()<<" : "<<flight3.getdep()<<" : "<<
        flight3.getseats()<<endl;

        cout<<"data saved successfully.."<<endl;
        out.close();
    }

    bool exit=false;
    while(!exit){
        cout<<"welcome to airline management system"<<endl;
        cout<<"------------------------------------"<<endl;
        cout<<"1. Reserve a seat"<<endl;
        cout<<"2. Exit."<<endl;
        cout<<"enter your choice: ";
        int val;
        cin>>val;

        if(val==1){
            display();
            string flight;
            cout<<"enter flight no: ";
            cin>>flight;

            if(flight==flight1.getflight() && flight1.getseats()> 0){
                flight1.update(flight);
            }
            else if(flight1.getseats()<=0){
                cout<<"sorry, seats not available :("<<endl;
            }

            if(flight==flight2.getflight() && flight2.getseats()> 0){
                flight2.update(flight);
            }
            else if(flight2.getseats()<=0){
                cout<<"sorry, seats not available :("<<endl;
            }

            if(flight==flight3.getflight() && flight3.getseats()> 0){
                flight3.update(flight);
            }
            else if(flight3.getseats()<=0){
                cout<<"sorry, seats not available :("<<endl;
            }
            Sleep(5000);
        }
        else if(val==2){
            exit=true;
            cout<<"Good Luck! :)"<<endl;
            cout<<"-------------"<<endl;
            Sleep(3000);
        }
    }
}