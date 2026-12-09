// Sortowanie przez kopcowanie (heapsort) - tablica T[1..n], kopiec typu max
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <clocale>

using namespace std;

const int N = 10001;        // T[0] nieuzywane - miesci N-1 elementow
long long porownania = 0;   // licznik porownan (zadanie 3)

void zamien ( int T[ ], int a, int b )
{
    int tmp = T[ a ];
    T[ a ] = T[ b ];
    T[ b ] = tmp;
}

void wypisz ( int T[ ], int n )
{
    for ( int k = 1; k <= n; k++ )
        cout << T[ k ] << " ";
    cout << endl;
}

bool posortowana ( int T[ ], int n )
{
    for ( int k = 2; k <= n; k++ )
        if ( T[ k - 1 ] > T[ k ] ) return false;
    return true;
}

// Zadanie 1: heapify - wezel i w dol kopca T[1..n]
void heapify ( int T[ ], int i, int n )
{
    int older;

    while ( 2 * i <= n )
    {
        //dopisac kod: older <- starszy syn
        older = 2 * i;
        if ( older + 1 <= n && ++porownania && T[ older + 1 ] > T[ older ] )
            older++;

        //dopisac kod: zamiana i i = older albo break
        if ( ++porownania && T[ older ] > T[ i ] )
        {
            zamien( T, i, older );
            i = older;
        }
        else
            break;
        //usunac po uzupelnieniu
    }
}

// Zadanie 1: budowanie kopca od dolu
void budujkopiec ( int T[ ], int n )
{
    //dopisac kod: petla i = n/2 .. 1, heapify
    for ( int i = n / 2; i >= 1; i-- )
        heapify( T, i, n );
}

// Zadanie 2: sortowanie przez kopcowanie
void heapsort ( int T[ ], int n )
{
    budujkopiec( T, n );
    //dopisac kod: petla k = n .. 2
    //dopisac kod: zamiana T[1] i T[k], heapify T[1..k-1]
    for ( int k = n; k >= 2; k-- )
    {
        zamien( T, 1, k );
        heapify( T, 1, k - 1 );
    }
}

// Gotowe: sortowanie przez wstawianie z licznikiem porownan
void wstawianie ( int T[ ], int n )
{
    int i, j, x;
    for ( i = 2; i <= n; i++ )
    {
        x = T[ i ];
        j = i - 1;
        while ( j >= 1 && ++porownania && T[ j ] > x )
        {
            T[ j + 1 ] = T[ j ];
            j--;
        }
        T[ j + 1 ] = x;
    }
}

// Zadanie 3: dane 0 - losowe, 1 - rosnace, 2 - malejace
long long eksperyment ( int n, int dane, bool kopiec )
{
    static int T[ N ];
    for ( int k = 1; k <= n; k++ )
    {
        //dopisac kod: zamiast 0 - wartosc zalezna od dane
        if ( dane == 0 )      T[ k ] = rand( ) % 10000;
        else if ( dane == 1 ) T[ k ] = k;
        else                  T[ k ] = n - k + 1;
    }
    porownania = 0;
    if ( kopiec ) heapsort( T, n );
    else          wstawianie( T, n );
    if ( !posortowana( T, n ) ) return -1;   // blad sortowania
    return porownania;
}

int main( )
{
    setlocale( LC_CTYPE, "Polish" );

    // TEST 1 - stale dane
    int A[ 11 ] = { 0, 13, 2, 23, 26, 7, 32, 19, 34, 43, 14 };   // A[0] nieuzywane
    int n = 10;

    cout << "TEST 1 - stale dane\n";
    cout << "przed:          "; wypisz( A, n );
    budujkopiec( A, n );
    cout << "kopiec:         "; wypisz( A, n );
    cout << "oczekiwane:     43 34 32 26 14 23 19 2 13 7\n";
    heapsort( A, n );
    cout << "po sortowaniu:  "; wypisz( A, n );
    cout << "oczekiwane:     2 7 13 14 19 23 26 32 34 43\n\n";

    // TEST 2 - dane losowe
    int B[ 21 ];
    srand( time( NULL ) );
    n = 20;
    for ( int k = 1; k <= n; k++ )
        B[ k ] = rand( ) % 100;
    cout << "TEST 2 - dane losowe\n";
    cout << "przed:          "; wypisz( B, n );
    heapsort( B, n );
    cout << "po sortowaniu:  "; wypisz( B, n );
    cout << "posortowana:    " << ( posortowana( B, n ) ? "tak" : "NIE" ) << "\n\n";

    // TEST 3 - eksperyment (zadanie 3), -1 = tablica nieposortowana
    cout << "TEST 3 - liczba porownan\n";
    cout << "         |  kopcowanie                  |  wstawianie\n";
    cout << "      n  |   losowe  rosnace malejace    |    losowe   rosnace  malejace\n";
    int ile[ 3 ] = { 100, 1000, 10000 };
    for ( int k = 0; k < 3; k++ )
    {
        cout << setw( 7 ) << ile[ k ] << "  |";
        for ( int d = 0; d < 3; d++ )
            cout << setw( 9 ) << eksperyment( ile[ k ], d, true );
        cout << "    |";
        for ( int d = 0; d < 3; d++ )
            cout << setw( 10 ) << eksperyment( ile[ k ], d, false );
        cout << endl;
    }
    return 0;
}