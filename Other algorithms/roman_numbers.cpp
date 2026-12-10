vector<string> letters = {"IV", "XL", "CD", "M?"};

string to_roman(int n) {
    string s;
    int powah = 1000;
    for (int d = 3; d >= 0; d--) {
        int x = (n / powah) % 10;
        if ((x % 5) == 4) {
            s.push_back(letters[d][0]);
            x++;
        }
        if (5 <= x && x <= 8) s.push_back(letters[d][1]);
        if (x == 10) s.push_back(letters[d+1][0]);
        if (x % 5 <= 3) {
            for (int j = 0; j < x % 5; j++) {
                s.push_back(letters[d][0]);
            }
        }
        powah /= 10;
    }
    return s;
}
