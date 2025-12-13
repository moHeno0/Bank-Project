#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>

using namespace std;

void ShowMainMunue();

const string FileName = "Client.text";

struct sClient
{
    string AcccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance;
    bool MarkDelete;

};

enum enChoiceOpreator
{
    eShowAccount = 1, eAddAccount = 2,
    eDeleteAccount = 3, eUpdateAccount = 4,
    eFindAccount = 5, eExit = 6
};
void GoToBackMainMeune()
{
    cout << "\n\nPress any key to go back to Main Menue....";
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    cin.get();
    ShowMainMunue();
}
int ReadMainMenueOption()
{
    int num;
    do {
        cout << "Please Enter Your Option ? : ";
        cin >> num; 
    } while (num < 1 || num >6);
    return num;
}
void ShowAllClientsScreen()
{
    vector<sClient> vClients = LoadClienintsDataFromFile(FileName);
    
    cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
    cout << "\n______________________________________________________";
    cout << "__________________________________________\n" << endl;

    cout << "| " << left << setw(15) << "Account Number";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n______________________________________________________";
    cout << "_________________________________________\n";

    if (vClients.size() == 0)
    {
        cout << "\t\t\t\tNo Clients Available In The System!";
    }
    else
    {
        for (sClient c : vClients)
        {
            PrintClientRecordLine(c);
            cout << endl;
        }
    }
    cout << "\n______________________________________________________";
    cout << "_________________________________________\n";

}
void PrintClientRecordLine(sClient client)
{
    cout << "\n______________________________________________________";
    cout << "_________________________________________\n";

    cout << "Account Number  : " << client.AcccountNumber << endl;
    cout << "Pin Code        : " << client.AcccountNumber << endl;
    cout << "Name            : " << client.AcccountNumber << endl;
    cout << "Phone           : " << client.AcccountNumber << endl;
    cout << "Account Balance : " << client.AcccountNumber << endl;

    cout << "\n______________________________________________________";
    cout << "_________________________________________\n";

}
vector<sClient> LoadClienintsDataFromFile(string FileName )
{
    vector<sClient> vClients;
    fstream MyFile;
    MyFile.open(FileName, ios::in);

    if (MyFile.is_open())
    {
        sClient client;
        string Line;
        while (getline(MyFile, Line))
        {
            client = ConvertLineToRecord(Line);
            vClients.push_back(client);
        }
        MyFile.close();
    }
    return vClients;
}
string ConvertRecordToLine(sClient client,string sep = "#//#")
{
    string Line;

    Line += client.AcccountNumber + sep;
    Line += client.PinCode + sep;
    Line += client.Name + sep;
    Line += client.Phone + sep;
    Line += to_string(client.AccountBalance);

    return Line;
}
sClient ConvertLineToRecord(string Line, string sep = "#//#")
{
    sClient client;
    vector<string>vString = SplitFun(Line,sep);
    client.AcccountNumber = vString[0];
    client.PinCode = vString[1];
    client.Name = vString[2];
    client.Phone = vString[3];
    client.AccountBalance = stod(vString[4]);

    return client;
}
bool ClientExistsByAccountNumber(string AccountNumber,string FileName)
{
    vector<sClient> vClients;
    fstream MyFile;
    MyFile.open(FileName, ios::in);
    
    if (MyFile.is_open())
    {
        string Line;
        sClient client;

        while (getline(MyFile, Line))
        {
            client = ConvertLineToRecord(Line);
            if (client.AcccountNumber == AccountNumber)
            {
                MyFile.close();
                return true;
            }
            vClients.push_back(client);
        }
        MyFile.close();
    }
    return false;
}
sClient ReadNewClient()
{
    sClient client;
    cout << "Enter the Account Number ? : ";
    getline(cin >> ws, client.AcccountNumber);

    while(ClientExistsByAccountNumber(client.AcccountNumber, FileName))
    {
        cout << "\nClient with [" << client.AcccountNumber << "] already exists, Enter Another Account Number !? : ";
        getline(cin >> ws, client.AcccountNumber);
    }

    cout << "Enter the Pin Code ? : ";
    getline(cin, client.PinCode);

    cout << "Enter the Name of Account ? : ";
    getline(cin, client.Name);

    cout << "Enter the Phone ? : ";
    getline(cin, client.Phone);

    cout << "Enter the Account Balance ? : ";
    cin >> client.AccountBalance;

    return client;
}
vector<string> SplitFun(string s,string del)
{
    vector<string>vString;
    int pos;
    string sWord;

    while ((pos = s.find(del)) != std::string::npos)
    {
        sWord = s.substr(0, pos);

        if (sWord != "")
        {
            vString.push_back(sWord);
            s = s.erase(0, pos + del.length());
        }
        if (s != "")
        {
            vString.push_back(s);
        }

    }
    return vString;

}
void ShowAddNewClientsScreen()
{
    cout << "\n---------------------------------------\n";
    cout << "\tAdd New Clients Scrren";
    cout << "\n---------------------------------------\n";

    AddNewClients();

}
void AddDataLineToFile(string FileName, string Line)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out | ios::app);

    if (MyFile.is_open())
    {
        while (getline(MyFile, Line))
        {
            MyFile << Line << endl;
        }
        MyFile.close();
    }

}
void AddNewClient()
{
    sClient client;
    client = ReadNewClient();
    AddDataLineToFile(FileName, ConvertRecordToLine(client));
}
void AddNewClients()
{
    char AddMore = 'Y';
    do {
        cout << "Adding New Client:\n\n";
        AddNewClient();
        cout << "\nClient Added Successfully, do you want to add more clients Y/N ?";
        cin >> AddMore;
    } while (toupper(AddMore) == 'Y');
}
string ReadClientAccountNumber()
{
    string AccountNumber;
    cout << "Please Enter Account Number ? : ";
    cin >> AccountNumber;

    return AccountNumber;

}
bool FindClientByAccountNumber(string AccountNumber, vector<sClient> vClient,sClient &client)
{
    for (sClient& c : vClient)
    {
        if (c.AcccountNumber == AccountNumber)
        {
            client = c;
            return true;
        }
    }
    return false;
}
void PrintClientCard(sClient Client)
{
    cout << "\nThe following are the client details:\n";
    cout << "-----------------------------------";
    cout << "\nAccout Number: " << Client.AcccountNumber;
    cout << "\nPin Code : " << Client.PinCode;
    cout << "\nName : " << Client.Name;
    cout << "\nPhone : " << Client.Phone;
    cout << "\nAccount Balance: " << Client.AccountBalance;
    cout << "\n-----------------------------------\n";
}
bool MarkClientForDeleteByAccountNumber(string AccountNumber,
    vector <sClient>& vClients)
{
    for (sClient& C : vClients)
    {
        if (C.AcccountNumber == AccountNumber)
        {
            C.MarkDelete = true;
            return true;
        }
    }
    return false;
}
vector <sClient> SaveCleintsDataToFile(string FileName, vector
    <sClient> vClients)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out);//overwrite
    string DataLine;
    if (MyFile.is_open())
    {
        for (sClient C : vClients)
        {
            if (C.MarkDelete == false)
            {
                //we only write records that are not marked fordelete.
                    DataLine = ConvertRecordToLine(C);
                MyFile << DataLine << endl;
            }
        }
        MyFile.close();
    }
    return vClients;
}
bool DeleteClientByAccountNumber(string AccountNumber, vector<sClient>& vClient)
{
    sClient client;
    char Answer = 'n';

    if (FindClientByAccountNumber(AccountNumber, vClient, client))
    {
        PrintClientCard(client);
        
        cout << "\n\nAre you sure you want delete this client? y/n ? : ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            MarkClientForDeleteByAccountNumber(AccountNumber, vClient);
            SaveCleintsDataToFile(FileName, vClient);

            vClient = LoadClienintsDataFromFile(FileName);

            cout << "\n\nClient Dleted Successfully.";
            return true;
        }

    }
}
void ShowDeleteClientsScreen()
{
    cout << "\n------------------------------------\n";
    cout << "\tDelete Client Screen";
    cout << "\n------------------------------------\n";

    vector<sClient> vClients = LoadClienintsDataFromFile(FileName);
    string AccountNumber = ReadClientAccountNumber();
    DeleteClientByAccountNumber(AccountNumber, vClients);
}
bool FindClientByAccountNumber(string AccountNumber, vector
    <sClient> vClients, sClient& Client)
{
    for (sClient C : vClients)
    {
        if (C.AcccountNumber == AccountNumber)
        {
            Client = C;
            return true;
        }
    }
    return false;
}
sClient ChangeClientRecord(string AccountNumber)
{
    sClient Client;
    Client.AcccountNumber = AccountNumber;
    cout << "\n\nEnter PinCode? ";
    getline(cin >> ws, Client.PinCode);
    cout << "Enter Name? ";
    getline(cin, Client.Name);
    cout << "Enter Phone? ";
    getline(cin, Client.Phone);
    cout << "Enter AccountBalance? ";
    cin >> Client.AccountBalance;
 
    return Client;
}
bool UpdateClientByAccountNumber(string AccountNumber, vector<sClient>& vClients)
{
    sClient client;
    char Answer = 'n';

    if (FindClientByAccountNumber(AccountNumber, vClients, client))
    {
        PrintClientCard(client);
        cout << "\n\nAre you sure you want update this client? y/n   ? ";
            cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            for (sClient& C : vClients)
            {
                if (C.AcccountNumber == AccountNumber)
                {
                    C = ChangeClientRecord(AccountNumber);
                    break;
                }
            }
            SaveCleintsDataToFile(FileName, vClients);
            cout << "\n\nClient Updated Successfully.";
            return true;
        }
    }
    else
    {
        cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
        return false;
    }
}
    

void ShowUpdateClientsScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tUpdate Client Info Screen";
    cout << "\n-----------------------------------\n";

    vector <sClient> vClients = LoadClienintsDataFromFile(FileName);
    string AccountNumber = ReadClientAccountNumber();
    UpdateClientByAccountNumber(AccountNumber, vClients);
}
void ShowFindClientScreen()
{
    cout << "\n-----------------------------------\n";
    cout << "\tFind Client Screen";
    cout << "\n-----------------------------------\n";
    vector <sClient> vClients = LoadClienintsDataFromFile(FileName);
    sClient Client;
    string AccountNumber = ReadClientAccountNumber();
    if (FindClientByAccountNumber(AccountNumber, vClients,
        Client))
        PrintClientCard(Client);
    else
        cout << "\nClient with Account Number[" << AccountNumber << "] is not found! ";
}
void ShowExit()
{
    cout << "\nThink You , End Program\n";
}
void PerfromMainMenueOption(enChoiceOpreator Choie)
{
    switch (Choie)
    {
        case enChoiceOpreator::eShowAccount:
        {
            system("cls");
            ShowAllClientsScreen();
            GoToBackMainMeune();
            break;
        }
        case enChoiceOpreator::eAddAccount:
        {
            system("cls");
            ShowAddNewClientsScreen();
            GoToBackMainMeune();
            break;
        }
        case enChoiceOpreator::eDeleteAccount:
        {
            system("cls");
            ShowDeleteClientsScreen();
            GoToBackMainMeune();
            break;
        }
        case enChoiceOpreator::eUpdateAccount:
        {
            system("cls");
            ShowUpdateClientsScreen();
            GoToBackMainMeune();
            break;
        }
        case enChoiceOpreator::eFindAccount:
        {
            system("cls");
            ShowFindClientScreen();
            GoToBackMainMeune();
            break;
        }
        case enChoiceOpreator::eExit:
        {
            system("cls");
            ShowExit();
            break;
        }
    }
}
void ShowMainMunue()
{
    system("cls");
    cout << "========================================================\n";
    cout << "\t\tMain Menue Screen\n";
    cout << "========================================================\n";
    cout << "\t[1] Show Client List.\n" ;
    cout << "\t[2] Add New Client. \n";
    cout << "\t[3] Delete Client.\n"  ;
    cout << "\t[4] Update Client Info.\n";
    cout << "\t[5] Find Client.\n";
    cout << "\t[6] Exit.\n";
    cout << "========================================================\n";

    PerfromMainMenueOption((enChoiceOpreator)ReadMainMenueOption());


}
int main()
{

    ShowMainMunue();
    cin.ignore();
    cin.get();
    return 0;
}
