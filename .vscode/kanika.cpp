#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <limits>
#include <algorithm>

using namespace std;

string xorEncrypt(const string &s, int key = 7) 
{
    string out = s;
    for (size_t i = 0; i < out.size(); ++i)  out[i] = char(out[i] ^ key);
    return out;
}

struct Song 
{
    int id = 0;
    string name;
    string artist;
    string genre;
    int year = 0;
    float rating = 0.0f;
    bool favorite = false;

    void display() 
    const 
    {
        cout << "\nID: " << id
             << "\nName: " << name
             << "\nArtist: " << artist
             << "\nGenre: " << genre
             << "\nYear: " << year
             << "\nRating: " << rating << "/5.0";
        if (favorite)
        cout << "  ★ FAVORITE";
        cout << "\n" << string(40, '-') << "\n";
    }
};


bool loadUsers(vector<pair<string,string>> &users) 
{
    users.clear();

    ifstream in("users.txt");
    if (!in.good()) 
    return true;

    string line;
    try {
        while (getline(in, line)) 
        {
            if (line.empty()) 
            continue;

            size_t sep = line.find('|');
            if (sep == string::npos) 
            continue;

            string uname = line.substr(0, sep);
            string enc = line.substr(sep + 1);
            users.push_back({uname, enc});
        }
        return true;
    } 
    catch (...) 
    {
        cerr << "Error reading users file.\n";
        return false;
    }
}

bool saveUsers(const vector<pair<string,string>> &users) 
{
    try 
    {
        ofstream out("users.txt");
        if (!out) 
        return false;
        for (auto &u : users) out << u.first << "|" << u.second << "\n";
        return true;
    } 
    catch (...) 
    {
        cerr << "Error writing users file.\n";
        return false;
    }
}

bool userExists(const vector<pair<string,string>> &users, const string &uname) 
{
    for (auto &u : users) 
    if (u.first == uname) return true;
    return false;
}

class Database 
{
private:
    vector<Song> songs;
    string filename;

public:
    Database(const string &file) : filename(file) {
        loadFromFile();
    }

    ~Database()
    { 
        saveToFile(); 
    }

    void saveToFile() 
    {
        try {
            ofstream out(filename);
            if (!out) 
            {
                cerr << "Error writing songs file!\n";
                return;
            }
            for (const Song &s : songs) 
            {
                out << s.id << "|" 
                    << s.name << "|"
                    << s.artist << "|"
                    << s.genre << "|"
                    << s.year << "|"
                    << s.rating << "|"
                    << (s.favorite ? "1" : "0") << "\n";
            }
        } 
        catch (...) 
        {
            cerr << "Error saving songs.\n";
        }
    }

    void loadFromFile() 
    {
        songs.clear();
        ifstream in(filename);
        if (!in.good()) return;

        string line;
        try {
            while (getline(in, line)) 
            {
                if (line.empty()) 
                continue;

                string token;
                stringstream ss(line);
                Song s;

                try 
                {
                    getline(ss, token, '|');   
                    s.id = stoi(token);

                    getline(ss, s.name, '|');
                    getline(ss, s.artist, '|');
                    getline(ss, s.genre, '|');

                    getline(ss, token, '|');   
                    s.year = stoi(token);

                    getline(ss, token, '|');   
                    s.rating = stof(token);

                    getline(ss, token, '|');   
                    s.favorite = (token == "1");
                } 
                catch (...) 
                { 
                    continue;
                }
             

                songs.push_back(s);
            }
        } 
        catch (...) 
        {
            cerr << "Error loading songs.\n";
        }
    }

    bool idExists(int id) 
    {
        for (const Song &s : songs)
            if (s.id == id) 
        return true;
        return false;
    }

    
    void insertSong() 
    {
        try 
        {
            int id;
            cout << "\n--- ADD NEW SONG ---\nEnter Song ID: ";
            while (!(cin >> id)) 
            {
                cout << "Enter integer: ";
                cin.clear();
                cin.ignore(9999, '\n');
            }
            if (idExists(id)) 
            {
                cout << "Song ID exists!\n";
                cin.ignore(9999, '\n');
                return;
            }

            cin.ignore(9999, '\n');
            Song s;
            s.id = id;

            cout << "Song Name: "; 
            getline(cin, s.name);

            cout << "Artist: ";    
            getline(cin, s.artist);

            cout << "Genre: ";     
            getline(cin, s.genre);

            string tmp;
            cout << "Year: "; 
            getline(cin, tmp);

            try 
            { 
                s.year = stoi(tmp); 
            } 
            catch (...) 
            { 
                s.year = 0;
            }

            cout << "Rating (0-5): "; 
            getline(cin, tmp);

            try 
            { 
                s.rating = stof(tmp); 
            } 
            catch (...) 
            { 
                s.rating = 0; 
            }

            songs.push_back(s);
            saveToFile();
            cout << "Song added!\n";

        } 
        catch (...) 
        {
            cout << "Error adding song.\n";
        }
    }

    void displayAll() 
    {
        if (songs.empty()) 
        {
            cout << "\nNo songs.\n";
            return;
        }
        cout << "\n========== ALL SONGS ==========\n";
        for (const Song &s : songs) 
        s.display();
    }

    void searchById() 
    {
        int id;
        cout << "Song ID: ";
        while (!(cin >> id)) 
        {
            cout << "Enter integer: ";
            cin.clear();
            cin.ignore(9999, '\n');
        }
        for (const Song &s : songs)
            if (s.id == id)
            { s.display(); 
                return; 
            }

        cout << "Song not found.\n";
    }

    void searchByArtist() 
    {
        cin.ignore(9999, '\n');
        cout << "Artist: ";
        string q; 
        getline(cin, q);

        bool found = false;
        for (const Song &s : songs)
            if (s.artist.find(q) != string::npos) 
            {
                s.display(); 
                found = true;
            }

        if (!found) 
        cout << "Not found.\n";
    }

    void searchByGenre() 
    {
        cin.ignore(9999, '\n');
        cout << "Genre: ";
        string q; 
        getline(cin, q);

        bool found = false;
        for (const Song &s : songs)
            if (s.genre == q) 
            {
                s.display(); 
                found = true;
            }

        if (!found) 
        cout << "Not found.\n";
    }

    void updateSong() 
    {
        int id;
        cout << "Song ID to update: ";
        while (!(cin >> id)) 
        {
            cout << "Enter integer: ";
            cin.clear();
            cin.ignore(9999, '\n');
        }

        for (Song &s : songs) 
        {
            if (s.id == id) 
            {
                cout << "\n1.Name 2.Artist 3.Genre 4.Year 5.Rating 6.Favorite\nChoice: ";
                int ch; 
                cin >> ch;
                cin.ignore(9999, '\n');

                string t;

                if (ch == 1) 
                { cout << "Name: "; 
                    getline(cin, s.name); 
                }
                else if (ch == 2) 
                { 
                    cout << "Artist: "; 
                    getline(cin, s.artist); 
                }
                else if (ch == 3) 
                { 
                    cout << "Genre: "; 
                    getline(cin, s.genre); 
                }
                else if (ch == 4) 
                { 
                    cout << "Year: "; 
                    getline(cin, t); 
                    try 
                    { s.year = stoi(t);
                    } 
                    catch(...)
                    {

                    } 
                }
                else if (ch == 5) 
                {
                    cout << "Rating: "; 
                    getline(cin, t); 
                    try 
                    { 
                        s.rating = stof(t);
                    }
                    
                    catch(...)
                    {

                    } 
                }
                else if (ch == 6) 
                {
                     s.favorite = !s.favorite; 
                }

                saveToFile();
                cout << "Updated.\n";
                return;
            }
        }
        cout << "Not found.\n";
    }

    void deleteSong() 
    {
        int id;
        cout << "Song ID to delete: ";
        while (!(cin >> id)) {
            cout << "Enter integer: ";
            cin.clear(); 
            cin.ignore(9999, '\n');
        }

        for (size_t i = 0; i < songs.size(); i++)
            if (songs[i].id == id) 
            {
                songs.erase(songs.begin() + i);
                saveToFile();
                cout << "Deleted.\n";
                return;
            }

        cout << "Not found.\n";
    }

    void sortByName() 
    {
        sort(songs.begin(), songs.end(),
             [](auto &a, auto &b){ return a.name < b.name; });
        displayAll();
    }

    void sortByRating() 
    {
        sort(songs.begin(), songs.end(),
             [](auto &a, auto &b){ return a.rating > b.rating; });
        displayAll();
    }

    void showStatistics() 
    {
        if (songs.empty()) 
        { cout << "No songs.\n";
            return;
        }

        float total = 0;
        int minY = songs[0].year, maxY = songs[0].year;

        for (auto &s : songs) 
        {
            total += s.rating;
            minY = min(minY, s.year);
            maxY = max(maxY, s.year);
        }

        cout << "Total: " << songs.size()
             << "\nAvg Rating: " << total / songs.size()
             << "\nOldest: " << minY
             << "\nNewest: " << maxY << "\n";
    }

    void showTopRated() 
    {
        bool found = false;
        for (auto &s : songs)
            if (s.rating >= 4) 
            { 
                s.display(); 
                found = true; 
            }

        if (!found) 
        cout << "None.\n";
    }

    void toggleFavorite() 
    {
        int id;
        cout << "Song ID: ";
        while (!(cin >> id)) {
            cin.clear();
            cin.ignore(9999, '\n');
        }

        for (auto &s : songs)
            if (s.id == id) {
                s.favorite = !s.favorite;
                saveToFile();
                cout << "Toggled.\n";
                return;
            }

        cout << "Not found.\n";
    }

    void showFavorites() 
    {
        bool found = false;
        for (auto &s : songs)
            if (s.favorite) 
            {
                s.display(); 
                found = true;
            }

        if (!found) 
        cout << "No favorites.\n";
    }
};

//SIGNUP//
bool signupUser() 
{
    try 
    {
        vector<pair<string,string>> users;
        loadUsers(users);

        string uname, pass;
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
        cout << "\n=== SIGN UP ===\nUsername: ";
        getline(cin,uname);

        if (userExists(users, uname)) 
        {
            cout << "Username exists.\n"; 
            return false;
        }

        cout << "Password: ";
        cin >> pass;

        users.push_back({uname, xorEncrypt(pass)});
        saveUsers(users);

        cout << "Account created!\n";
        return true;

    } 
    catch (...)
    {
        cout << "Signup error.\n";
        return false;
    }
}

//LOGIN USER//
bool loginUser(string &logged) 
{
    try 
    {
        vector<pair<string,string>> users;
        loadUsers(users);

        if (users.empty()) 
        {
            cout << "No users. Sign up first.\n";
            return false;
        }

        string u, p;
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
        cout << "\n=== LOGIN ===\nUsername: ";
        getline(cin,u);
        cout << "Password: ";
        cin >> p;

        string enc = xorEncrypt(p);

        for (auto &us : users)
            if (us.first == u && us.second == enc) 
            {
                logged = u;
                cout << "Logged in.\n";
                return true;
            }

        cout << "Wrong credentials.\n";
        return false;

    } 
    catch (...) 
    {
        cout << "Login error.\n";
        return false;
    }
}

//MAIN BODY//

int main() 
{
    cout << "Simple Music Database (Multi-user)\n";

    while (true) 
    {
        cout << "\n1.Login  2.Signup  0.Exit\nChoice: ";
        int c;
        while (!(cin >> c)) 
        {
            cin.clear(); 
            cin.ignore(9999, '\n');
        }

        if (c == 0) 
        return 0;

        else if (c == 2) 
        {
            signupUser();
        }

        else if (c == 1) 
        {
            string user;
            if (!loginUser(user)) 
            continue;

            // per-user songs file
            string file = "songs_" + user + ".txt";
            Database db(file);

            int ch = -1;
            while (ch != 0) {
                cout << "\n=== MENU (" << user << ") ===\n";
                cout << "1.Add Song\n2.Display All\n3.Search by ID\n4.Search by Artist\n5.Search by Genre\n6.Update\n7.Delete\n8.Sort Name\n9.Sort Rating\n10.Statistics\n11.Top Rated (4+)\n12.Favorite Toggle\n13.Show Favorites\n0.Logout\nChoice: ";

                while (!(cin >> ch)) 
                {
                    cin.clear();
                    cin.ignore(9999, '\n');
                }

                switch (ch) 
                {
                    case 1: db.insertSong(); 
                    break;

                    case 2: db.displayAll(); 
                    break;

                    case 3: db.searchById(); 
                    break;

                    case 4: db.searchByArtist(); 
                    break;

                    case 5: db.searchByGenre(); 
                    break;

                    case 6: db.updateSong(); 
                    break;

                    case 7: db.deleteSong(); 
                    break;

                    case 8: db.sortByName(); 
                    break;

                    case 9: db.sortByRating(); 
                    break;

                    case 10: db.showStatistics(); 
                    break;

                    case 11: db.showTopRated(); 
                    break;

                    case 12: db.toggleFavorite(); 
                    break; 

                    case 13: db.showFavorites(); 
                    break;

                    case 0: cout << "Logging out...\n"; 
                    break;
                    
                    default: cout << "Invalid.\n";
                }
            }
        }
    }
    return 0;
}
