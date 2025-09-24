#include <iostream>
#include <cmath>
using namespace std;

void ec_points(int a, int b, int p) {
    cout << "Titik-titik Kurva Eliptik" << endl;
    cout << "-------------------------" << endl;

    for (int x = 0; x < p; x++) {
        for (int y = 0; y < p; y++) {
            int k = (y * y) % p;
            int m = (x * x * x + a * x + b) % p;
            if (k == m) {
                cout << "(" << x << "," << y << ")" << endl;
            }
        }
    }
}

static int EGCD(int a, int b, int& u, int& v) {
    u = 1;
    v = 0;
    int g = a;
    int u1 = 0;
    int v1 = 1;
    int g1 = b;
    while (g1 != 0) {
        int q = g / g1;
        int t1 = u - q * u1;
        int t2 = v - q * v1;
        int t3 = g - q * g1;
        u = u1;
        v = v1;
        g = g1;
        u1 = t1;
        v1 = t2;
        g1 = t3;
    }
    return g;
}

static int InvMod(int x, int n) {
    x = (x % n + n) % n;
    int u, v, g, z;
    g = EGCD(x, n, u, v);
    if (g != 1) {
        z = 0;
    } else {
        z = (u % n + n) % n;
    }
    return z;
}

int NegMod(int a, int p) {
    return (p - (a % p)) % p;
}

void add_points(int xp, int yp, int xq, int yq, int& xr, int& yr, int p) {
    if (xp == xq && yp == yq) {
        // Kasus penggandaan titik
        int a_val = (3 * xp * xp) % p;
        int b_val = (2 * yp) % p;
        if (b_val == 0) {
            xr = -1; // Mewakili titik di tak terhingga
            yr = -1;
            return;
        }
        int s = (a_val * InvMod(b_val, p)) % p;
        xr = (s * s - xp - xq) % p;
        if (xr < 0) xr += p;
        yr = (s * (xp - xr) - yp) % p;
        if (yr < 0) yr += p;
        return;
    }
    
    if (xp == xq) { // P + (-P) = O
        xr = -1;
        yr = -1;
        return;
    }
    
    int n = (yp - yq + p) % p;
    int d = (xp - xq + p) % p;
    int s = (n * InvMod(d, p)) % p;
    
    xr = (s * s - xp - xq) % p;
    if (xr < 0) xr += p;
    yr = (s * (xp - xr) - yp) % p;
    if (yr < 0) yr += p;
}

void add_double(int xp, int yp, int& xr, int& yr, int a, int p) {
    if (yp == 0) { // Kasus khusus untuk menggandakan titik di sumbu-x
        xr = -1; // Mewakili titik di tak terhingga
        yr = -1;
        return;
    }
    
    int n = (3 * xp * xp + a) % p;
    int d = (2 * yp) % p;
    
    int s = (n * InvMod(d, p)) % p;
    
    xr = (s * s - 2 * xp) % p;
    if (xr < 0) xr += p;
    yr = (s * (xp - xr) - yp) % p;
    if (yr < 0) yr += p;
}

void scalar_multiplication(int xp, int yp, int k, int a, int p, int& PUx, int& PUy) {
    if (k == 0) {
        PUx = -1;
        PUy = -1;
        return;
    }
    
    PUx = xp;
    PUy = yp;

    for (int i = 1; i < k; ++i) {
        add_points(PUx, PUy, xp, yp, PUx, PUy, p);
    }
}

void key_generation(int Px, int Py, int k, int a, int p, int& PUx, int& PUy) {
    scalar_multiplication(Px, Py, k, a, p, PUx, PUy);
}

void encryption(int Mx, int My, int k, int a, int p, int PUx, int PUy, int& Cx, int& Cy) {
    int xr, yr;
    scalar_multiplication(PUx, PUy, k, a, p, xr, yr);
    add_points(Mx, My, xr, yr, Cx, Cy, p);
}

void decryption(int Cx, int Cy, int k, int a, int p, int x1, int y1, int& Mx, int& My) {
    int xr, yr;
    scalar_multiplication(x1, y1, k, a, p, xr, yr);
    
    int neg_yr = NegMod(yr, p);
    add_points(Cx, Cy, xr, neg_yr, Mx, My, p);
}

int main() {
    int a, b, p;
    cout << "Masukkan bilangan prima: ";
    cin >> p;

    bool check;
    do {
        check = false;
        cout << "Masukkan nilai a: ";
        cin >> a;
        cout << "Masukkan nilai b: ";
        cin >> b;
        if (((4 * a * a * a + 27 * b * b) % p) == 0) {
            cout << "Nilai Anda tidak memenuhi syarat" << endl;
            cout << "Silakan masukkan nilai lagi" << endl;
            check = true;
        }
    } while (check);

    cout << "-----------------------------------" << endl;
    ec_points(a, b, p);

    int Px, Py, PUax, PUay, PUbx, PUby, Mx, My, Cx, Cy, m, n;
    
    cout << "Kunci" << endl;
    cout << "------------------" << endl;
    cout << "Pilih titik dasar (x,y) dari kurva: ";
    cin >> Px >> Py;

    cout << "Pilih kunci privat untuk Alice: ";
    cin >> m;
    key_generation(Px, Py, m, a, p, PUax, PUay);
    cout << "Kunci publik Alice adalah (" << PUax << "," << PUay << ")" << endl;

    cout << "Pilih kunci privat untuk Bob: ";
    cin >> n;
    key_generation(Px, Py, n, a, p, PUbx, PUby);
    cout << "Kunci publik Bob adalah (" << PUbx << "," << PUby << ")" << endl;

    cout << "---------------------------------------" << endl;
    cout << "Enkripsi/Dekripsi" << endl;
    cout << "--------------------" << endl;
    cout << "Pilih titik pesan (x,y) dari kurva (untuk enkripsi): ";
    cin >> Mx >> My;

    int x1, y1;
    scalar_multiplication(Px, Py, m, a, p, x1, y1);
    encryption(Mx, My, n, a, p, PUbx, PUby, Cx, Cy);
    
    cout << "Cipher adalah (" << Cx << "," << Cy << ")" << endl;
    
    cout << "Alice mengirim pasangan pesan ((" << x1 << "," << y1 << "),(" << Cx << "," << Cy << "))" << endl;
    cout << "----------------------------------" << endl;
    cout << "Bob menerima pesan dan memulai dekripsi" << endl;
    
    int bob_secret_x, bob_secret_y;
    scalar_multiplication(x1, y1, n, a, p, bob_secret_x, bob_secret_y);
    decryption(Cx, Cy, n, a, p, x1, y1, Mx, My);
    
    cout << "Pesan yang didekripsi adalah (" << Mx << "," << My << ")" << endl;
    
    // Ganti getch() dengan pause standar
    cout << "\nProgram selesai. Tekan Enter untuk keluar...";
    cin.ignore(); // buang newline sisa input
    cin.get();    // tunggu Enter
    return 0;
}