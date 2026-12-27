using hash_t = uint16_t;
string s;
vector<string> input;
vector<hash_t> hashes;
bool contains(string s, char x) {
    for (char a : s) if (x == a) return 1;
    return 0;
}
string normalize(string s) {
    string t;
    forn(i, s.size()) {
        char x = s[i];
        if (x == '/' and i + 1 < s.size() and s[i + 1] == '/') break;
        if (contains(" \n\t\r\0", x));
        else t.push_back(x);
    }
    return t;
}
hash_t Hash(string s) {
    hash_t B = 313, ans = 0;
    for (char x : s) ans = ans * B + x;
    return ans;
}
int main() {    // no considera comentarios multilinea /* */
    while (getline(cin, s)) input.push_back(s), hashes.push_back(Hash(normalize(s)));
    cout << setfill('0');
    uint16_t pre = 0;
    int cnt = 0;
    forn(i, hashes.size()) {
        pre += hashes[i];
        if (normalize(input[i]).empty()) cout << "   ";
            else cout << setw(3) << ++cnt;
        cout << " | " << setw(5) << pre << " | " << setw(5) << hashes[i] << "\t" << input[i] << endl;
    }
}