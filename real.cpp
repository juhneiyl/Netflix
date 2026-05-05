/****************************************************************
* Group Number: 4
* Group Members: Janelle Rhian Barrera, Humphrey Barcon, Koby Bongat, Alexander Paul Jimenez, John Paul Macario
* FAct2 - Team Netflix
****************************************************************/

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

// BASE CLASS — parent of Movie and Series (Hierarchical Inheritance)
class Content {
protected:
    string title;
    int duration;
    double rating;
    string contentType;

public:
    Content(string t, int d, double r, string type)
        : title(t), duration(d), rating(r), contentType(type) {

        // Constructor output to verify execution order
        string display = "[" + contentType + "] Created: " + title;
        cout << " | " << left << setw(51) << display << " |" << endl;
    }

    virtual void displayInfo() const {
        cout << " |  Title    : " << left << setw(40) << title << "|" << endl;
        cout << " |  Duration : " << left << setw(40) << (to_string(duration) + " mins") << "|" << endl;
        cout << " |  Rating   : " << left << setw(40) << (to_string(rating).substr(0, 3) + "/10") << "|" << endl;
    }

    virtual void showDetails() const { displayInfo(); }

    void play(bool isFirst) const {
        cout << " |                                                     |" << endl;
        if (isFirst)
            cout << " | --- Now Streaming ---                               |" << endl;
        else
            cout << " | --- Up Next ---                                     |" << endl;

        string line = "[" + contentType + "] " + title + " (" + to_string(duration) + " mins)";
        cout << " |   " << left << setw(50) << line << "|" << endl;
    }

    string getTitle() const { return title; }
    string getType() const { return contentType; }
    virtual ~Content() {}
};

// DERIVED CLASS 1: Movie
class Movie : public Content {
private:
    string director;
    string genre;

public:
    Movie(string t, int d, double r, string dir, string g)
        : Content(t, d, r, "Movie"), director(dir), genre(g) {
    }

    void displayInfo() const override {
        Content::displayInfo();
        cout << " |  Director : " << left << setw(40) << director << "|" << endl;
        cout << " |  Genre    : " << left << setw(40) << genre << "|" << endl;
    }

    void showDetails() const override {
        cout << " |                                                     |" << endl;
        cout << " |  [Movie Details]                                    |" << endl;
        displayInfo();
    }
};

// DERIVED CLASS 2: Series
class Series : public Content {
private:
    int seasons;
    int episodes;

public:
    Series(string t, int d, double r, int s, int e)
        : Content(t, d, r, "Series"), seasons(s), episodes(e) {
    }

    void displayInfo() const override {
        Content::displayInfo();
        cout << " |  Seasons  : " << left << setw(40) << seasons << "|" << endl;
        cout << " |  Episodes : " << left << setw(40) << episodes << "|" << endl;
    }

    void showDetails() const override {
        cout << " |                                                     |" << endl;
        cout << " |  [Series Details]                                   |" << endl;
        displayInfo();
    }
};

/* AGGREGATION: Playlist aggregates Content
Content objects exist independently outside Playlist.
Deleting Playlist does NOT delete the Content objects. */
class Playlist {
private:
    string name;
    string owner;
    vector<Content*> contents; // AGGREGATION

public:
    Playlist(string n, string o) : name(n), owner(o) {}

    void addContent(Content* c) {
        contents.push_back(c);
    }

    void playAll() const {
        for (size_t i = 0; i < contents.size(); i++)
            contents[i]->play(i == 0);
    }

    void showPlaylist() const {
        cout << "\n -------------------------------------------------------" << endl;
        cout << " |                  Playlist Overview                  |" << endl;
        cout << " -------------------------------------------------------" << endl;
        cout << " | Playlist : " << left << setw(40) << name << " |" << endl;
        cout << " | Owner    : " << left << setw(40) << owner << " |" << endl;
        cout << " | Items    : " << left << setw(40) << contents.size() << " |" << endl;
        cout << " -------------------------------------------------------" << endl;

        int i = 1;
        for (const auto& c : contents) {
            string header = "[" + to_string(i++) + "] " + c->getType() + ": " + c->getTitle();
            cout << " | " << left << setw(52) << header << "|" << endl;
            c->showDetails();
            cout << " -------------------------------------------------------" << endl;
        }
    }
    int getCount() const { return (int)contents.size(); }
};

int main() {
    cout << " -------------------------------------------------------" << endl;
    cout << " |    Group 4: Netflix Streaming Platform (FAct2)      |" << endl;
    cout << " -------------------------------------------------------" << endl;

    // 1. Create objects of derived classes (Verified by Constructor Output)
    cout << "\n -------------------------------------------------------" << endl;
    cout << " |                  Loading Content                    |" << endl;
    cout << " -------------------------------------------------------" << endl;
    Movie m1("Girl, Boy, Bakla, Tomboy", 105, 5.7, "Wenn V. Deramas", "Comedy");
    Movie m2("She's Dating the Gangster", 115, 7.6, "Cathy Garcia-Molina", "Rom-Com");
    Series s1("Duang With You", 70, 9.1, 1, 12);
    Series s2("Haikyuu!!", 25, 8.7, 4, 85);
    cout << " -------------------------------------------------------" << endl;

    // 2. Call inherited functions
    cout << "\n -------------------------------------------------------" << endl;
    cout << " |                    Now Streaming                    |" << endl;
    cout << " -------------------------------------------------------" << endl;
    m1.play(true);
    s1.play(false);
    cout << " |                                                     |" << endl;
    cout << " -------------------------------------------------------" << endl;

    // 3. Polymorphism & Content Details
    cout << "\n -------------------------------------------------------" << endl;
    cout << " |                 Content Details                     |" << endl;
    cout << " -------------------------------------------------------" << endl;
    m1.showDetails();
    cout << " |                                                     |" << endl;
    s1.showDetails();
    cout << " |                                                     |" << endl;
    cout << " -------------------------------------------------------" << endl;

    // 4. Aggregation Test (Building Playlist)
    cout << "\n -------------------------------------------------------" << endl;
    cout << " |               Building Playlist                     |" << endl;
    cout << " -------------------------------------------------------" << endl;
    Playlist p1("My Favorites", "juhneiyl nihao ma");
    p1.addContent(&m1);
    p1.addContent(&m2);
    p1.addContent(&s1);
    p1.addContent(&s2);

    cout << " |                                                     |" << endl;
    string countMsg = "Added " + to_string(p1.getCount()) + " items to playlist.";
    cout << " | " << left << setw(52) << countMsg << "|" << endl;
    cout << " |                                                     |" << endl;
    cout << " -------------------------------------------------------" << endl;

    // 5. Play All & Full Overview
    cout << "\n -------------------------------------------------------" << endl;
    cout << " |                Playing Playlist                     |" << endl;
    cout << " -------------------------------------------------------" << endl;
    p1.playAll();
    cout << " |                                                     |" << endl;
    cout << " -------------------------------------------------------" << endl;

    p1.showPlaylist();

    return 0;
}
