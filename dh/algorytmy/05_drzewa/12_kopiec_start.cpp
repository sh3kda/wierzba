// Kolejka priorytetowa typu max - kopiec binarny w tablicy
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <climits>
#include <clocale>

using namespace std;

const int N = 1001;         // T[0] nieuzywane - miesci N-1 elementow
const int BRAK = INT_MAX;   // wynik findmax...() dla pustej kolejki

struct QueueEl
{
    int priority, data;
};

class priorityqueue
{
  private:
    QueueEl T[ N ];
    int n;              // liczba elementow
    int comparisons;    // porownania w ostatnim insert

  public:
    priorityqueue( );
    bool empty ( void );
    bool full ( void );
    int  findmaxdata ( void );
    int  findmaxpriority ( void );
    void insert ( int priority, int data );
    void deletemax ( void );
    void print ( void );
    int  lastcomparisons ( void );
};

priorityqueue::priorityqueue( )
{
    n = 0;
    comparisons = 0;
}

bool priorityqueue::empty ( void ) { return n == 0; }
bool priorityqueue::full ( void )  { return n == N - 1; }
int  priorityqueue::lastcomparisons( ) { return comparisons; }

int priorityqueue::findmaxdata ( void )
{
    if ( n ) return T[ 1 ].data;
    else     return BRAK;
}

int priorityqueue::findmaxpriority ( void )
{
    if ( n ) return T[ 1 ].priority;
    else     return BRAK;
}

void priorityqueue::insert ( int priority, int data )
{
    int i, j;
    QueueEl tmp;

    comparisons = 0;
    if ( full( ) ) return;

    n++;
    i = n;
    //dopisac kod: T[i] <- priority, data
    //dopisac kod: j <- ojciec i

    while ( false )  //dopisac warunek
    {
        //dopisac kod: zamiana T[i] i T[j]
        //dopisac kod: i <- j, j <- ojciec i
    }
}

void priorityqueue::deletemax ( void )
{
    int i, older;
    QueueEl tmp;

    if ( n == 0 ) return;
    T[ 1 ] = T[ n ];
    n--;

    i = 1;
    while ( 2 * i <= n )
    {
        //dopisac kod: older <- starszy syn
        //dopisac kod: zamiana albo break
        break;  //usunac po uzupelnieniu
    }
}

void priorityqueue::print ( void )
{
    //dopisac kod
}

// Zadanie 3: suma porownan dla n wstawien
long long eksperyment ( int n, bool rosnace )
{
    priorityqueue Q;
    long long suma = 0;
    //dopisac kod: petla i = 1..n, insert
    //dopisac kod: suma += porownania
    return suma;
}

int main( )
{
    setlocale( LC_CTYPE, "Polish" );

    // TEST 1 - dane z wykladu
    priorityqueue A;
    int wyklad[ 10 ] = { 54, 43, 22, 20, 31, 18, 4, 5, 16, 47 };

    cout << "TEST 1 - procesy z wykladu (numer|priorytet)\n";
    for ( int k = 0; k < 10; k++ )
    {
        A.insert( wyklad[ k ], k + 1 );
        cout << k + 1 << "|" << wyklad[ k ]
             << "   porownan: " << A.lastcomparisons( ) << endl;
    }
    cout << "tablica po insert:    "; A.print( );
    cout << "oczekiwane:           54 47 22 20 43 18 4 5 16 31\n";
    A.deletemax( );
    cout << "tablica po deletemax: "; A.print( );
    cout << "oczekiwane:           47 43 22 20 31 18 4 5 16\n\n";

    // TEST 2 - dane losowe
    priorityqueue Q;
    int i, p, v;
    srand( time( NULL ) );

    cout << "TEST 2 - procesy z losowym priorytetem (numer|priorytet)\n";
    for ( i = 1; i <= 10; i++ )
    {
        v = i;
        p = rand( ) % 100;
        Q.insert( p, v );
        cout << v << "|" << p << "   porownan: " << Q.lastcomparisons( ) << endl;
    }
    cout << "tablica: "; Q.print( );
    cout << "kolejka: ";
    for ( int k = 0; !Q.empty( ) && k < 100; k++ )   // limit: ochrona przed petla
    {
        cout << Q.findmaxdata( ) << "|" << Q.findmaxpriority( ) << " ";
        Q.deletemax( );
    }

    // TEST 3 - eksperyment (zadanie 3)
    cout << "\n\nTEST 3 - laczna liczba porownan w insert\n";
    cout << "     n    losowe   rosnace\n";
    int ile[ 3 ] = { 10, 100, 1000 };
    for ( int k = 0; k < 3; k++ )
        cout << setw( 6 ) << ile[ k ] << setw( 10 ) << eksperyment( ile[ k ], false )
             << setw( 10 ) << eksperyment( ile[ k ], true ) << endl;
    return 0;
}
