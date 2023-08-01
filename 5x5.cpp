#define CPPHTTPLIB_OPENSSL_SUPPORT
#include "httplib.h"
#include <iostream>
#include <vector>
#include <string.h>
#include "tool.h"
using namespace std;

struct Puzzle;
class Map;
Puzzle get5x5();
string submit(Puzzle p, Map m);
void hallSubmit(string solparams);
void dfs(int t, Map m, Puzzle p);
class MD5;

/* MD5 consts */
#define A 0x67452301
#define B 0xefcdab89
#define C 0x98badcfe
#define D 0x10325476
const char str16[] = "0123456789abcdef";
const unsigned int T[] = {
	0xd76aa478,0xe8c7b756,0x242070db,0xc1bdceee,
	0xf57c0faf,0x4787c62a,0xa8304613,0xfd469501,
	0x698098d8,0x8b44f7af,0xffff5bb1,0x895cd7be,
	0x6b901122,0xfd987193,0xa679438e,0x49b40821,
	0xf61e2562,0xc040b340,0x265e5a51,0xe9b6c7aa,
	0xd62f105d,0x02441453,0xd8a1e681,0xe7d3fbc8,
	0x21e1cde6,0xc33707d6,0xf4d50d87,0x455a14ed,
	0xa9e3e905,0xfcefa3f8,0x676f02d9,0x8d2a4c8a,
	0xfffa3942,0x8771f681,0x6d9d6122,0xfde5380c,
	0xa4beea44,0x4bdecfa9,0xf6bb4b60,0xbebfbc70,
	0x289b7ec6,0xeaa127fa,0xd4ef3085,0x04881d05,
	0xd9d4d039,0xe6db99e5,0x1fa27cf8,0xc4ac5665,
	0xf4292244,0x432aff97,0xab9423a7,0xfc93a039,
	0x655b59c3,0x8f0ccc92,0xffeff47d,0x85845dd1,
	0x6fa87e4f,0xfe2ce6e0,0xa3014314,0x4e0811a1,
	0xf7537e82,0xbd3af235,0x2ad7d2bb,0xeb86d391 };
const unsigned int s[] = { 7,12,17,22,7,12,17,22,7,12,17,22,7,12,17,22,
						   5,9,14,20,5,9,14,20,5,9,14,20,5,9,14,20,
						   4,11,16,23,4,11,16,23,4,11,16,23,4,11,16,23,
						   6,10,15,21,6,10,15,21,6,10,15,21,6,10,15,21 };
/* MD5 consts end */

struct Puzzle {
	string task;
	string hash;
	string param;
};

class Map {
public:
	bool con[5][5];
	bool yn[5][5];
	Map() {
		memset(con, 0, sizeof(con));
		memset(yn, 0, sizeof(yn));
	}
	string clue[2][5];

	void printm();
	bool check(string task);
	bool checkCol(int t, string sclue);
	bool checkRow(int t, string sclue);
	string serialize();
	string getClueCol(int t);
	string getClueRow(int t);
	void setConfrim(int i, int j, bool con);
	void setBlock(int i, int j, bool yn);
	void makeClue();
	string getClue();
};

void Map::printm() {
	for (int i = 0; i < 5; i++) {
		for (int j = 0; j < 5; j++) {
			if (con[i][j]) {
				cout << yn[i][j] ? "y" : "n";
			}
			else {
				cout << " ";
			}
		}
		cout << ";" << endl;
	}
}

bool Map::check(string task) {
	/*int j = 0;
	for (int i = 0; i < 5; i++) {
		string buff = "";
		while (p.task[j] != '/') {
			buff += p.task[j];
			j++;
		}
		j++;
		if (!checkCol(i, buff)) {
			return false;
		}
	}
	for (int i = 0; i < 5; i++) {
		string buff = "";
		while (p.task[j] != '/' && j != p.task.size()) {
			buff += p.task[j];
			j++;
		}
		j++;
		if (!checkRow(i, buff)) {
			return false;
		}
	}
	cout << "[LOG] state " << serialize() << " made through check func" << endl;
	return true;*/
	cout << getClue() << endl;
	return getClue() == task;
}

bool Map::checkCol(int t, string sclue) {
	vector<int> stat;
	int goon = 0;
	for (int i = 0; i < 5; i++) {
		if (yn[i][t]) {
			goon++;
		}
		else {
			if (goon != 0) {
				stat.push_back(goon);
			}
			goon = 0;
		}
	}
	if (goon != 0) {
		stat.push_back(goon);
	}
	string buff = "";
	for (int i = 0; i < stat.size(); i++) {
		buff += (stat[i] + '0');
		if (i < stat.size() - 1) {
			buff += '.';
		}
	}
	return buff == sclue;
}

bool Map::checkRow(int t, string sclue) {
	vector<int> stat;
	int goon = 0;
	for (int i = 0; i < 5; i++) {
		if (yn[t][i]) {
			goon++;
		}
		else {
			if (goon != 0) {
				stat.push_back(goon);
			}
			goon = 0;
		}
	}
	if (goon != 0) {
		stat.push_back(goon);
	}
	string buff = "";
	for (int i = 0; i < stat.size(); i++) {
		buff += (stat[i] + '0');
		if (i < stat.size() - 1) {
			buff += '.';
		}
	}
	return buff == sclue;
}

string Map::serialize() {
	string t = "";
	for (int i = 0; i < 5; i++) {
		for (int j = 0; j < 5; j++) {
			t += (yn[i][j] ? 'y' : 'n');
		}
	}
	return t;
}

string Map::getClueCol(int t) {
	vector<int> stat;
	int goon = 0;
	for (int i = 0; i < 5; i++) {
		if (yn[i][t]) {
			goon++;
		}
		else {
			if(goon != 0) stat.push_back(goon);
			goon = 0;
		}
	}
	if(goon != 0) stat.push_back(goon);
	string buff = "";
	for (int i = 0; i < stat.size(); i++) {
		buff += (stat[i] + '0');
		buff += '.';
	}
	cout << stat.size() << " " << buff << endl;
	return buff.substr(0, buff.size() - 1);
}

string Map::getClueRow(int t) {
	vector<int> stat;
	int goon = 0;
	for (int i = 0; i < 5; i++) {
		if (yn[t][i]) {
			goon++;
		}
		else {
			stat.push_back(goon);
			goon = 0;
		}
	}
	stat.push_back(goon);
	string buff = "";
	for (int i = 0; i < stat.size(); i++) {
		if (stat[i] == 0) continue;
		buff += (stat[i] + '0');
		buff += '.';
	}
	return buff.substr(0, buff.size() - 1);
}

void Map::setConfrim(int i, int j, bool conn) {
	con[i][j] = conn;
}

void Map::setBlock(int i, int j, bool ynn) {
	yn[i][j] = ynn;
	clue[0][j] = getClueCol(j);
	clue[1][i] = getClueRow(i);
}

// 制作
void Map::makeClue() {
	for(int i = 0; i < 5; i++) {
		clue[0][i] = getClueCol(i);
		clue[i][i] = getClueRow(i);
	}
}

// 获取
string Map::getClue() {
	string buff = "";
	for (int i = 0; i < 2; i++) {
		for (int j = 0; j < 5; j++) {
			buff += clue[i][j] + '/';
		}
	}
	return buff.substr(0, buff.size() - 1);
}

/*****************************************/

void dfs(int t, Map m, Puzzle p) {
	if (t > 24) {
		if (m.check(p.task)) {
			m.printm();
			cout << "[LOG] submit." << endl;
			string solparams = submit(p, m);
			cout << "[LOG] solparams: " << solparams << endl;
			hallSubmit(solparams);
		}
		return;
	}
	int i = t / 5;
	int j = t % 5;
	m.con[i][j] = true;
	m.setBlock(i, j, 1);
	dfs(t + 1, m, p);
	m.setBlock(i, j, 0);
	dfs(t + 1, m, p);
	m.con[i][j] = false;
}

Puzzle get5x5() {
	Puzzle puz;
	httplib::Client cli("https://cn.puzzle-nonograms.com");
	auto resp = cli.Get("/");
	if (resp->status != 200) {
		cout << "[ERR] http GET faild when getting puzzle, status code: " << resp->status << endl;
		return puz;
	}
	cout << "[LOG] http get successful." << endl;
	string ress = resp->body;
	string taskMark = "task = '";
	string hashMark = "hashedSolution: '";
	string paramMark = "name=\"param\" value=\"";
	int i = ress.find(taskMark);
	if (i >= ress.length()) {
		cout << "[ERR] no task found" << endl;
		return puz;
	}
	cout << "[LOG] task found" << endl;
	string buff = "";
	for (i += taskMark.size(); ress[i] != '\''; i++) {
		buff += ress[i];
	}
	puz.task = buff;
	i = ress.find(hashMark);
	if (i >= ress.length()) {
		cout << "[ERR] no hash found" << endl;
		return puz;
	}
	cout << "[LOG] hash found" << endl;
	buff = "";
	for (i += hashMark.size(); ress[i] != '\''; i++) {
		buff += ress[i];
	}
	puz.hash = buff;
	i = ress.find(paramMark);
	if (i >= ress.length()) {
		cout << "[ERR] no param found" << endl;
		return puz;
	}
	cout << "[LOG] param found" << endl;
	buff = "";
	for (i += paramMark.size(); ress[i] != '\"'; i++) {
		buff += ress[i];
	}
	puz.param = buff;
	return puz;
}

string submit(Puzzle p, Map m) {
	httplib::Client cli("https://cn.puzzle-nonograms.com");
	httplib::Params params{
		{ "robot", "1" },
		{ "b", "1" },
		{ "size", "0" },
		{ "param", p.param },
		{ "w", "5" },
		{ "h", "5" },
		{ "ansH", "nnnnnnnnnnnnnnnnnnnnnnnnn" }, // TODO
		{ "ready", "+++完成+++" }
	};
	auto res = cli.Post("/", params);
	if (res->status != 200) {
		cout << "[ERR] http POST faild when submitting, status code: " << res->status << endl;
		return "";
	}
	string ress = res->body;
	string solparamsMark = "name=\"solparams\" value=\"";
	int i = ress.find(solparamsMark);
	if (i > ress.size()) {
		cout << "[ERR] Wrong ans." << endl;
		return "";
	}
	cout << "[LOG] solparams found" << endl;
	string buff = "";
	for (i += solparamsMark.size(); ress[i] != '\"'; i++) {
		buff += ress[i];
	}
	return buff;
}

void hallSubmit(string solparams) {
	httplib::Client cli("https://cn.puzzle-nonograms.com");
	httplib::Params params{
		{ "submitscore", "1" },
		{ "solparams", solparams },
		{ "robot", "1" },
		{ "email", "h2so4@mhyc.eu.org" } // config your email here
	};
	auto res = cli.Post("/hallsubmit.php", params);
	if (res->status == 200) {
		cout << "[LOG] hall submit returned 200 OK." << endl;
	}
	else {
		cout << "[ERR] hall submit faild, status code: " << res->status << endl;
	}
}




int main() {
	//Puzzle p = get5x5();
	//cout << p.task << endl;
	//cout << p.hash << endl;
	//cout << p.param << endl;
	//Map m;
	//dfs(0, m, p);

	Map m;
	m.yn[1][0] = 1;
	m.yn[1][1] = 1;
	m.yn[2][1] = 1;
	m.yn[3][1] = 1;
	m.yn[0][2] = 1;
	m.yn[0][3] = 1;
	m.yn[0][4] = 1;
	m.yn[2][3] = 1;
	m.yn[2][4] = 1;
	m.yn[3][3] = 1;
	m.yn[3][4] = 1;
	m.yn[4][3] = 1;
	m.yn[4][4] = 1;
	m.makeClue();
	cout << m.check("3/2/1.2/1.2/2/1/3/1/1.3/1.3");
}






/* Tool MD5 */

class MD5 {
private:
	unsigned int tempA, tempB, tempC, tempD, strlength;
public:
	MD5() {
		tempA = A;
		tempB = B;
		tempC = C;
		tempD = D;
		strlength = 0;
	}
	// F函数
	unsigned int F(unsigned int b, unsigned int c, unsigned int d) {
		return (b & c) | ((~b) & d);
	}
	// G函数
	unsigned int G(unsigned int b, unsigned int c, unsigned int d) {
		return (b & d) | (c & (~d));
	}
	// H函数
	unsigned int H(unsigned int b, unsigned int c, unsigned int d) {
		return b ^ c ^ d;
	}
	// I函数
	unsigned int I(unsigned int b, unsigned int c, unsigned int d) {
		return c ^ (b | (~d));
	}
	// 移位操作函数
	unsigned int shift(unsigned int a, unsigned int n) {
		return (a << n) | (a >> (32 - n));
	}
	// 编码函数
	string encode(string src) {
		vector<unsigned int> rec = padding(src);
		for (unsigned int i = 0; i < strlength / 16; i++) {
			unsigned int num[16];
			for (int j = 0; j < 16; j++) {
				num[j] = rec[i * 16 + j];
			}
			iterateFunc(num, 16);
		}
		return format(tempA) + format(tempB) + format(tempC) + format(tempD);
	}
	// 循环压缩
	void iterateFunc(unsigned int* X, int size = 16) {
		unsigned int a = tempA,
			b = tempB,
			c = tempC,
			d = tempD,
			rec = 0,
			g, k;
		for (int i = 0; i < 64; i++) {
			if (i < 16) {
				// F迭代
				g = F(b, c, d);
				k = i;
			}
			else if (i < 32) {
				// G迭代
				g = G(b, c, d);
				k = (1 + 5 * i) % 16;
			}
			else if (i < 48) {
				// H迭代
				g = H(b, c, d);
				k = (5 + 3 * i) % 16;
			}
			else {
				// I迭代
				g = I(b, c, d);
				k = (7 * i) % 16;
			}
			rec = d;
			d = c;
			c = b;
			b = b + shift(a + g + X[k] + T[i], s[i]);
			a = rec;
		}
		tempA += a;
		tempB += b;
		tempC += c;
		tempD += d;
	}
	// 填充字符串
	vector<unsigned int> padding(string src) {
		// 以512位,64个字节为一组
		unsigned int num = ((src.length() + 8) / 64) + 1;
		vector<unsigned int> rec(num * 16);
		strlength = num * 16;
		for (unsigned int i = 0; i < src.length(); i++) {
			// 一个unsigned int对应4个字节，保存4个字符信息
			rec[i >> 2] |= (int)(src[i]) << ((i % 4) * 8);
		}
		// 补充1000...000
		rec[src.length() >> 2] |= (0x80 << ((src.length() % 4) * 8));
		// 填充原文长度
		rec[rec.size() - 2] = (src.length() << 3);
		return rec;
	}
	// 整理输出
	string format(unsigned int num) {
		string res = "";
		unsigned int base = 1 << 8;
		for (int i = 0; i < 4; i++) {
			string tmp = "";
			unsigned int b = (num >> (i * 8)) % base & 0xff;
			for (int j = 0; j < 2; j++) {
				tmp = str16[b % 16] + tmp;
				b /= 16;
			}
			res += tmp;
		}
		return res;
	}
};

