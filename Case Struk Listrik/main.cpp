#include <iostream>
#include <string>

using namespace std;

string rpad(string t, int panjang){
    int iSpace = panjang - (int)t.length();
    string space = "";
    for(int i = 0; i < iSpace; i++){
        space += " ";
    }
    return t + space;
}

string lpad(string t, int panjang){
    int iSpace = panjang - (int)t.length();
    string space = "";
    for(int i = 0; i < iSpace; i++){
        space += " ";
    }
    return space + t;
}

void garis(int panjang = 40){
    cout << "+";
    for(int i = 0; i < panjang; i++){
        cout << "-";
    }
    cout << "+" << endl;
}

// fungsi sederhana untuk menentukan tarif dan beban dari daya
void getTarifBeban(int daya, long long &tarifPerKwh, long long &bebanBulanan){
    if(daya <= 450){
        tarifPerKwh = 415;   // contoh angka
        bebanBulanan = 20000;
    } else if(daya <= 900){
        tarifPerKwh = 605;
        bebanBulanan = 30000;
    } else if(daya <= 1300){
        tarifPerKwh = 1352;
        bebanBulanan = 40000;
    } else {
        tarifPerKwh = 1467;
        bebanBulanan = 50000;
    }
}

int main(){
    // --- Input identitas pelanggan ---
    string idPelanggan, namaPelanggan;
    int daya;
    int pemakaianKwh;

    cout << "=== INPUT DATA PELANGGAN LISTRIK ===" << endl;
    cout << "ID Pelanggan     : ";
    cin >> idPelanggan;
    cout << "Nama Pelanggan   : ";
    cin >> namaPelanggan;
    cout << "Daya (VA)        : ";
    cin >> daya;
    cout << "Pemakaian (kWh)  : ";
    cin >> pemakaianKwh;

    // --- Input komponen biaya ---
    int persenPPJ;
    long long biayaAdmin;
    long long diskonRp;
    long long bayar;

    cout << "PPJ (%)          : ";
    cin >> persenPPJ;
    cout << "Biaya Admin (Rp) : ";
    cin >> biayaAdmin;
    cout << "Diskon (Rp)      : ";
    cin >> diskonRp;

    // --- Hitung tarif & beban ---
    long long tarifPerKwh;
    long long bebanBulanan;
    getTarifBeban(daya, tarifPerKwh, bebanBulanan);

    // --- Hitung komponen tagihan ---
    long long biayaPemakaian = (long long)pemakaianKwh * tarifPerKwh;
    long long ppj = biayaPemakaian * persenPPJ / 100;
    long long totalTagihan = biayaPemakaian + bebanBulanan + biayaAdmin + ppj - diskonRp;

    if(totalTagihan < 0) totalTagihan = 0; // jaga-jaga kalau diskon kelewat besar

    cout << "Uang dibayar (Rp): ";
    cin >> bayar;

    long long kembalian = bayar - totalTagihan;

    // --- CETAK STRUK ---
    cout << endl << endl;
    garis(40);
    cout << "|" << rpad("   STRUK PEMBAYARAN LISTRIK", 38) << "|" << endl;
    garis(40);

    cout << "| " << rpad("ID Pelanggan", 15) << ": "
         << rpad(idPelanggan, 20) << "|" << endl;
    cout << "| " << rpad("Nama", 15) << ": "
         << rpad(namaPelanggan, 20) << "|" << endl;
    cout << "| " << rpad("Daya (VA)", 15) << ": "
         << rpad(to_string(daya), 20) << "|" << endl;
    cout << "| " << rpad("Pemakaian", 15) << ": "
         << rpad(to_string(pemakaianKwh) + " kWh", 20) << "|" << endl;
    garis(40);

    cout << "| " << rpad("Keterangan", 20)
         << "| " << lpad("Nominal (Rp)", 14) << " |" << endl;
    garis(40);

    cout << "| " << rpad("Biaya Pemakaian", 20)
         << "| " << lpad(to_string(biayaPemakaian), 14) << " |" << endl;
    cout << "| " << rpad("Biaya Beban", 20)
         << "| " << lpad(to_string(bebanBulanan), 14) << " |" << endl;
    cout << "| " << rpad("Biaya Admin", 20)
         << "| " << lpad(to_string(biayaAdmin), 14) << " |" << endl;
    cout << "| " << rpad("PPJ (" + to_string(persenPPJ) + "%)", 20)
         << "| " << lpad(to_string(ppj), 14) << " |" << endl;
    cout << "| " << rpad("Diskon", 20)
         << "| " << lpad("-" + to_string(diskonRp), 14) << " |" << endl;

    garis(40);

    cout << "| " << rpad("TOTAL TAGIHAN", 20)
         << "| " << lpad(to_string(totalTagihan), 14) << " |" << endl;
    garis(40);

    cout << "| " << rpad("Uang Dibayar", 20)
         << "| " << lpad(to_string(bayar), 14) << " |" << endl;
    cout << "| " << rpad("Kembalian", 20)
         << "| " << lpad(to_string(kembalian), 14) << " |" << endl;
    garis(40);

    cout << endl << "Terima kasih telah membayar listrik." << endl;

    return 0;
}

