#include<iostream>
#include<fstream>
#include<cstdlib>
#include<ctime>
#include<string>
#include<thread>
#include<chrono>
using namespace std;

void clearScreen() {
    #ifdef _WIN32
        std::system("cls");
    #else
        cout<<"\033[2J\033[1;1H";
    #endif
}

void slower(const string &text, int delay=30)
{
    for(char c:text){
        cout<<c<<flush;
        this_thread::sleep_for(chrono::milliseconds(delay));
    }
    cout<<endl;
}

int check_error()
{
    int num;
    while(true){
        cin>>num;
        if(cin.fail()){
            cin.clear();
            cin.ignore(300, '\n');
            cout<<"Please Enter Number!!!\n";
            continue;

        }
        return num;
    }
}

void random_password(string &rand_pass)
{
    string charact="!@#$%^&*1234567890ABCDEFGHIKJLMNOPQRSTUXWZabcdefgikjlmnopqrstuxwz";

    int len;
    cout<<"Press (0) To Exit!\n";
    cout<<"Enter Length Of Password: ";
    len=check_error();
    if(len==0)
        return;
    else{
    srand(time(0));
    for(size_t i=0; i<len; i++){
        rand_pass+=charact[rand()%charact.length()];
    }
  }
        return;
}

bool capital(const string &random_password)
{
    char c;
    for(c:random_password){
        if(isupper(c))
          return true;
    }
    return false;
}
bool small(const string &random_password)
{
    char s;
    for(s:random_password){
        if(islower(s))
            return true;
    }
    return false;
}
bool digital(const string &random_password)
{
    char d;
    for(d:random_password){
        if(isdigit(d))
            return true;
    }
    return false;
}
bool special_char(const string &random_password)
{
    string charctar="!@#$%^&*";
    char sc;
    for(sc:random_password){
        if(charctar.find(sc)!=string::npos)
           return true;
    }
    return false;
}

string check_power(const string &random_password)
{
    int strength=capital(random_password)+small(random_password)+digital(random_password)+special_char(random_password);
    cout<<"Power Of Password: ";
    if(strength==4)
        return "Very Strong";
    else if(strength==3)
        return "Good";
    else
        return "Weak";
}

string encrype(const string &random_password, int shift=3)
{
    string encr="";
    for(char e:random_password){
        if(isalpha(e)){
            char base=islower(e)?'a':'A';
            e=(e-base+shift)%26+base;
        }
        else if(isdigit(e))
            e=(e-'0'+shift)%10+'0';
        encr+=e;
    }
    return encr;
}

string decryption(const string &random_password, int shift=-3)
{
    string dencr="";
    for(char e:random_password){
        if(isalpha(e)){
            char base=islower(e)?'a':'A';
            e=(e-base+shift+26)%26+base;
        }
        else if(isdigit(e))
            e=(e-'0'+shift+10)%10+'0';
        dencr+=e;
    }
    return dencr;
}

void user_password()
{

    ifstream save_read("Save_User_Password.txt");
    if(!save_read.is_open())
    {
        string save_pass, encry="";
        cout<<"==========WELCOME:)==========\n";
        cout<<"Enter New Main Password: \n";
        cin>>save_pass;
        encry=encrype(save_pass);
        ofstream save_write("Save_User_Password.txt");
        if(save_write.is_open())
        {
            save_write<<encry<<endl;
            save_write.close();
        }
        system("pause");
        clearScreen();
    }

}

void note1(const string password)
{
ofstream pass_save("Save_Password.txt", ios::app);
string answer, note="";
cout<<"Do You Want To Add Notes?\n";
cin>>answer;
if(answer=="YES" | answer=="Yes" | answer=="yes" | answer=="Y" | answer=="y"){
    cout<<"Enter The Note: \n";
    cin.ignore();
    getline(cin, note);
    if(pass_save.is_open()){
        pass_save<<password<<"|"<<note<<endl;
        pass_save.close();
        system("pause");
        clearScreen();
    }
}
else if(answer=="NO" | answer=="No" | answer=="no" | answer=="N" | answer=="n"){
    if(pass_save.is_open()){
        pass_save<<password<<endl;
        pass_save.close();
        system("pause");
        clearScreen();
    }
}
else{
    cout<<"Try Again!\n";
    note1(password);
    }
}

void add_note(const string password)
{
string answer3;
cout<<"Do You Want Save This Password?\n";
cin>>answer3;
if(answer3=="YES" | answer3=="Yes" | answer3=="yes" | answer3=="Y" | answer3=="y")
{
    note1(password);
}
else if(answer3=="NO" | answer3=="No" | answer3=="no" | answer3=="N" | answer3=="n"){
    system("pause");
    clearScreen();
    return;
  }
else{
    cout<<"Try Again!\n";
    add_note(password);
    }
}

void password_by_user(const string password)
{
    string encry="";
    ofstream pass_save("Save_Password.txt", ios::app);
    encry=encrype(password);
    add_note(encry);
}

void view_password()
{
    ifstream show("Save_Password.txt");
    if(show.is_open()){
        string line;
        int i=1;
        while(getline(show, line)){
            cout<<i<<"-"<<line<<endl;
            i++;
        }
        show.close();
    }
}

string my_getline(istream& in)
{
    string line;
    char ch;
    while(in.get(ch)&&ch!='\n')
        line+=ch;
    return line;
}
int tr=0;

int main()
{
    ofstream pass_save("Save_Password.txt", ios::app);
    ifstream pass_save1("Save_Password.txt");
    string answer, pass="";
    int choose;
    user_password();
    ifstream password("Save_User_Password.txt");
    if(password.is_open()){
        string line;
        cout<<"Enter Main Password: ";
        cin>>pass;
        pass=encrype(pass);
        cin.ignore();
        system("pause");
        clearScreen();
        while(getline(password, line))
            if(pass==line){
                system("color 6");
                slower("Welcome Back:)");
                system("pause");
                clearScreen();
                while(true){
                    start:
                    string password="", encry="", decry="";
                    system("color 1");
                    cout<<"==========PASSWORD PROGRAM==========\n";
                    cout<<"1-Make Random Password\n";
                    cout<<"2-Decryption The Password\n";
                    cout<<"3-Encryption The Password\n";
                    cout<<"4-Add a New Password By User\n";
                    cout<<"5-Show Your All Password\n";
                    cout<<"6-Exit\n";
                    cout<<"-----------------------------------------\n";
                    cout<<"Choose on Item: ";
                    choose=check_error();
                    system("pause");
                    clearScreen();
                    if(choose==1){
                        system("color 7");
                        cout<<"----------Make Random Password----------\n";
                        random_password(password);
                        cout<<"-------------------------------------\n";
                        cout<<"The Random Password: "<<password<<endl;
                        if(password==""){
                            system("pause");
                            clearScreen();
                            goto start;
                        }
                        cout<<"-------------------------------------\n";
                        cout<<check_power(password)<<endl;
                        encry=encrype(password);
                        cout<<"-------------------------------------\n";
                        cout<<"The Password After Encryption: "<<encry<<endl;
                        cout<<"-------------------------------------\n";
                        add_note(encry);
                    }
                    else if(choose==2){
                        system("color 4");
                        cout<<"----------Decryption The Password----------\n";
                        cout<<"Write (end) To Exit!\n";
                        cout<<"Enter The Encrypted Password: ";
                        cin>>password;
                        if(password=="end"){
                            system("pause");
                            clearScreen();
                            goto start;
                        }
                        decry=decryption(password);
                        cout<<decry<<endl;
                        system("pause");
                        clearScreen();
                    }
                    else if(choose==3){
                        system("color 4");
                        cout<<"----------Encryption The Password----------\n";
                        cout<<"Write (end) To Exit!\n";
                        cout<<"Enter The Password: ";
                        cin>>password;
                        if(password=="end"){
                            system("pause");
                            clearScreen();
                            goto start;
                        }
                        encry=encrype(password);
                        cout<<encry<<endl;
                        system("pause");
                        clearScreen();
                    }
                    else if(choose==4){
                        system("color 6");
                        cout<<"----------Add a New Password By User----------\n";
                        cout<<"Write (end) To Exit!\n";
                        cout<<"Enter The Password: ";
                        cin>>password;
                        if(password=="end"){
                            system("pause");
                            clearScreen();
                            goto start;
                        }
                        password_by_user(password);
                    }
                    else if(choose==5){
                        system("color 1");
                        cout<<"----------Show Your All Password----------\n";
                        view_password();
                        system("pause");
                        clearScreen();
                    }
                    else if(choose==6){
                        here:
                        system("color 5");
                        cout<<"----------Exit Of Program----------\n";
                        cout<<"Do You Want Exit?\n";
                        cin>>answer;
                        if(answer=="YES" | answer=="Yes" | answer=="yes" | answer=="Y" | answer=="y"){
                            cout<<"Thank You For Using My Program:)\n";
                            cout<<"Created By Dark Knight:-\n";
                            system("pause");
                            break;
                        }
                        else if(answer=="NO" | answer=="No" | answer=="no" | answer=="N" | answer=="n"){
                            system("pause");
                            clearScreen();
                        }
                        else{
                            cout<<"Try Again!\n";
                            system("pause");
                            clearScreen();
                            goto here;
                        }
                    }
                }
            }
            else if(pass!=line){
                tr++;
                if(tr==5){
                    cout<<"You Have Exceeded The Maximum Number Of Attempts!!!\n";
                    cout<<"Good Bye:(\n";
                    system("pause");
                    break;
                }
                else{
                    cout<<"The Password Not Correct:(!\n";
                    cout<<"Try Again!\n";
                    return main();
                }
            }
        }
    }
