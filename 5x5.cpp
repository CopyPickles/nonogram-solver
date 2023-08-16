#define CPPHTTPLIB_OPENSSL_SUPPORT
#include "httplib.h"
#include <iostream>
#include <vector>
#include <string.h>
#include <map>
#include <chrono>
#include <cstdio>
#include <regex>
#include "md5.h"
using namespace std;
using namespace chrono;



struct Puzzle;
class Map;
Puzzle get5x5();
string submit(Puzzle p, Map m);
void hallSubmit(string solparams, string encodedEmail);
void dfs(int t, Map m, map<string, string>& bru, md5::MD5& hasher);
string replaceax(string s, string a, string x);
string uriEncode(string s);
void printPercent(float percnet);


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
	return getClue() == task;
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
			if (goon != 0) stat.push_back(goon);
			goon = 0;
		}
	}
	if (goon != 0) stat.push_back(goon);
	string buff = "";
	for (int i = 0; i < stat.size(); i++) {
		buff += (stat[i] + '0');
		buff += '.';
	}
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
			if (goon != 0) stat.push_back(goon);
			goon = 0;
		}
	}
	if (goon != 0) stat.push_back(goon);
	string buff = "";
	for (int i = 0; i < stat.size(); i++) {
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
	clue[1][i] = getClueRow(i);
	clue[0][j] = getClueCol(j);
}

// 制作
void Map::makeClue() {
	for (int i = 0; i < 5; i++) {
		clue[0][i] = getClueCol(i);
		clue[1][i] = getClueRow(i);
	}
}

// 获取
string Map::getClue() {
	string buff = "";
	for (int i = 0; i < 2; i++) {
		for (int j = 0; j < 5; j++) {
			if (clue[i][j] == "") {
				return "";
			}
			buff += clue[i][j] + '/';
		}
	}
	return buff.substr(0, buff.size() - 1);
}

/*****************************************/

void dfs(int t, Map m, map<string, string>& bru, md5::MD5& hasher, int& cnt) {
	if (t > 24) {
		cnt++;
		if (cnt % (1 << 20) == 0) {
			printPercent(cnt / 335544.32);
		}
		if (m.getClue() == "") {
			return;
		}
		string sol = m.getClue() + m.serialize();
		string hashedSol = hasher.digestString(&(sol)[0]);
		bru[hashedSol] = m.serialize();
		return;
	}
	int i = t / 5;
	int j = t % 5;
	m.setBlock(i, j, 1);
	dfs(t + 1, m, bru, hasher, cnt);
	m.setBlock(i, j, 0);
	dfs(t + 1, m, bru, hasher, cnt);
}

Puzzle get5x5() {
	Puzzle puz;
	httplib::Client cli("https://www.puzzle-nonograms.com");
	cli.set_keep_alive(true);
	cli.set_connection_timeout(15, 0);
	httplib::Headers headers = {
		{ "User-Agent", "Mozilla/5.0 (Windows NT 10.0; Win64; x64; rv:109.0) Gecko/20100101 Firefox/116.0" },
		{ "Content-Type", "application/x-www-form-urlencoded" }
	};
	httplib::Params params{
		{ "new", "+++New+Puzzle+++" },
		{ "size", "0" },
		{ "w", "5" },
		{ "h", "5" }
	};
	auto resp = cli.Post("/", headers, params);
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
	string buff = "";
	for (i += taskMark.size(); ress[i] != '\''; i++) {
		buff += ress[i];
	}
	puz.task = buff;
	cout << "[LOG] task found: " << buff << endl;
	i = ress.find(hashMark);
	if (i >= ress.length()) {
		cout << "[ERR] no hash found" << endl;
		return puz;
	}
	buff = "";
	for (i += hashMark.size(); ress[i] != '\''; i++) {
		buff += ress[i];
	}
	puz.hash = buff;
	cout << "[LOG] hash found: " << buff << endl;
	i = ress.find(paramMark);
	if (i >= ress.length()) {
		cout << "[ERR] no param found" << endl;
		return puz;
	}
	buff = "";
	for (i += paramMark.size(); ress[i] != '\"'; i++) {
		buff += ress[i];
	}
	puz.param = buff;
	cout << "[LOG] param found" << endl;
	return puz;
}

string submit(Puzzle p, string serialize) {
	httplib::Client cli("https://www.puzzle-nonograms.com");
	cli.set_keep_alive(true);
	cli.set_connection_timeout(15, 0);
	string body = "robot=&b=1&size=0&param=" +
		uriEncode(p.param) +
		"&w=5&h=5&ansH=" + uriEncode(serialize) +
		"&ready=%2B%2B%2BDone%2B%2B%2B";
	httplib::Headers headers{
		{ "User-Agent", "Mozilla/5.0 (Windows NT 10.0; Win64; x64; rv:109.0) Gecko/20100101 Firefox/116.0" },
		{ "Content-Type", "application/x-www-form-urlencoded" }
	};
	auto res = cli.Post("/", headers, body, "application/x-www-form-urlencoded");
	if (res->status != 200) {
		cout << "[ERR] http POST faild when submitting, status code: " << res->status << endl;
		return "";
	}
	string ress = res->body;
	string solparamsMark = "name=\"solparams\" value=\"";
	string timeMark = "You have solved the puzzle in ";
	string buff = "";
	int i = ress.find(timeMark);
	for (i += timeMark.size(); ress[i] != '<'; i++) {
		buff += ress[i];
	}
	cout << "[LOG] time used: " << buff << endl;
	i = ress.find(solparamsMark);
	if (i > ress.size()) {
		cout << "[ERR] Wrong ans." << endl;
		return "";
	}
	cout << "[LOG] solparams found" << endl;
	buff = "";
	for (i += solparamsMark.size(); ress[i] != '\"'; i++) {
		buff += ress[i];
	}
	return buff;
}

void hallSubmit(string solparams, string encodedEmail) {
	httplib::Client cli("https://www.puzzle-nonograms.com");
	cli.set_follow_location(true);
	string body = "submitscore=1&solparams=" + uriEncode(solparams) + "&robot=&email=" + encodedEmail;
	cout << body << endl;
	httplib::Headers headers = {
		{ "User-Agent", "Mozilla/5.0 (Windows NT 10.0; Win64; x64; rv:109.0) Gecko/20100101 Firefox/116.0" }//,
		//{ "Content-Type", "application/x-www-form-urlencoded" }
	};
	httplib::Params params{
		{ "submitscore", "1" },
		{ "solparams", uriEncode(solparams) },
		{ "robot", "5" },
		{ "email", "h2so4@mhyc.eu.org" }
	};
	//auto res = cli.Post("/hallsubmit.php", headers, params); // 200 113
	auto res = cli.Post("/hallsubmit.php", body, "application/x-www-form-urlencoded"); //400
	//auto res = cli.Post("/hallsubmit.php", body, "multipart/form-data"); //200 no address
	//auto res = cli.Post("/hallsubmit.php", headers, body, "application/x-www-form-urlencoded");
	// content type in headers: 400
	// not in: 400
	//auto res = cli.Post("/hallsubmit.php", body.c_str(), size_t(sizeof(body)), "application/x-www-form-urlencoded");
	// 200 no address
	if (res->status == 302) {
		cout << "[LOG] hall submit returned 302 OK" << endl;
	}
	else {
		cout << "[ERR] hall submit faild, status code: " << res->status << endl;
		cout << "[LOG] Content-Type: " << res->get_header_value("Content-Type") << endl;
		try
		{
			cout << res->body;
		}
		catch (const exception& e)
		{
			cout << e.what() << endl;
		}
	}
	return;
}


int main() {
	string email = "h2so4@mhyc.eu.org";
	cout << "[LOG] email: " << email << endl;
	email = uriEncode(email);

	while (1) {
		string s;
		cin >> s;
		hallSubmit(s, email);
	}

	map<string, string> bru;
	Map m;
	md5::MD5 hasher;

	auto start = system_clock::now();
	cout << "[LOG] start dfs init" << endl;
	int cnt = 0;
	dfs(0, m, bru, hasher, cnt);
	auto end = system_clock::now();
	auto duration = duration_cast<microseconds>(end - start);
	cout << endl << "[LOG] dfs init end, time cost: " <<
		double(duration.count()) * microseconds::period::num / microseconds::period::den
		<< endl;

	bool next = true;

	while (next) {

		Puzzle p = get5x5();

		cout << bru[p.hash] << endl;

		usleep(10 * 1000000);

		string solparam = submit(p, bru[p.hash]);

		hallSubmit(solparam, email);

	}


	return 0;
}


string replaceax(string s, string a, string x) {
	int al = a.length();
	int sl = s.length();
	int pos = s.find(a);
	while (pos < sl && pos >= 0) {
		s.replace(pos, al, x);
		pos = s.find(a);
	}
	return s;
}

// this is not a complete uri encode function
// it only encode characters useful here
string uriEncode(string s) {
	return replaceax(
		replaceax(
			replaceax(
				replaceax(s, "/", "%2F"),
				"+", "%2B"),
			"@", "%40"),
		"=", "%3D");
}

void printPercent(float p) {
	p = int(p * 100 + 0.5) / 100.0;
	printf("\r");
	cout << "[";
	int a = p / 10;
	for (int i = 0; i < a; i++) {
		cout << "█";
	}
	if (int(p) % 10 >= 5) {
		a++;
		cout << "▌";
	}
	for (;a < 10; a++) {
		cout << " ";
	}
	cout << "] ";
	cout << p << "%   \b\b\b";
	cout.flush();
}
