/*
    Main Logic

        step 1. 아침 시간 Bij + 1

        step 2. 점심시간 
                그룹 형성. 
                대표자 선정 - 우선 순위 : 신앙심b 큰 사람, r 작은사람, c 작은 사람
                대표자에게 1씩 넘김. 대표자 = 그룹원 수 - 1 추가, 그룹원 -= 1
        
        step 3. 저녁 시간
                신앙 전파
                단일 음식 - 민트, 초코, 우유
                이중 조합 - 초코우유ㅡ 민트우유 , 민트초코
                삼중 조합 - 민트초코우유
                같은 그룹 내에서 순서 - 대표자의 신앙심이 높은 순, 행 작은순,열 작은순

        step 4. 전파 시간
                전파자는 b 1 남기고 간절함 x = B - 1 로 전파 사용 
                전파 방향은 b/4 -> 0 : 위 |||||| 1 : 아래 ||||| 2: 왼 |||| 3: 오른
                전파 방향 +1 씩 시도, 격자 밖으로 나가거나 간절함이 0이 되면 종료.
                전파 대상이 전파자와 음식이 같은 경우, 전파 x 다음으로 진행
                 y는 전파 대상의 신앙심(b)이라고 할때, 
                 전파 대상 x > y ,  강한 전파
                    동화 == 전파자는 간절함이 (y+1)만큼 감소, 전파 대상의 신앙심은 1 증가
                    전파자의 간절함이 0이 될 수도 있다. 이때, 전파자는 전파 진행 x 종료 
                x<= y, 약한 전파
                    전파 대상은 전파자의 음식의 모든 기본 음식 관심생김.
                    전파자는 건절함이 0이 되고, 더이상 전파를 진행하지 않지만, 대상의 ㅇ신앙심은 x만큼 증가
                    

                이미 전파 당했다면, 방어상태 당일 전파 x 방어상태여도 추가로 전파를 받는 것은 가능 




*/

#include<bits/stdc++.h>
using namespace std;

#define X first
#define Y second

const int MX = 50 + 2;
int n,t;

// C : 67 , T : 84 M : 77
int GR[MX][MX];
int B[MX][MX];

vector<pair<int,int>> ceos[4];
vector<pair<int,int>> ceos_seq;

void print_board(int arr[MX][MX]);

int food2num(int num){
    if(num <= 84) return 1;
    if(num > 84 && num <= 161) return 2;
    return 3;
    // if(num == )
}

int food2sum(int num1,int num2){

    set<int> se;
    if(num1 == 'C') se.insert('C');
    else if(num1 == 'T') se.insert('T');
    else if(num1 == 'M') se.insert('M');
    else if(num1 == 'C' + 'T'){
        se.insert('C'); se.insert('T');
    }
    else if(num1 == 'C' + 'M') {
        se.insert('C'); se.insert('M');
    }
    else if(num1 == 'T' + 'M') {
        se.insert('T'); se.insert('M');
    } else if(num1 == 'C' + 'T' + 'M') {
        se.insert('C'); se.insert('T'); se.insert('M'); 
    }

    if(num2 == 'C') se.insert('C');
    else if(num2 == 'T') se.insert('T');
    else if(num2 == 'M') se.insert('M');
    else if(num2 == 'C' + 'T'){
        se.insert('C'); se.insert('T');
    }
    else if(num2 == 'C' + 'M') {
        se.insert('C'); se.insert('M');
    }
    else if(num2 == 'T' + 'M') {
        se.insert('T'); se.insert('M');
    } else if(num2 == 'C' + 'T' + 'M') {
        se.insert('C'); se.insert('T'); se.insert('M'); 
    }
    
    int ret = 0;
    for(auto s: se) ret += s;
    return ret;
}

void morning_go(){
    for(int i = 1 ; i <=n ; i++){
        for(int j = 1 ; j <=n ; j++){
            B[i][j] += 1;
        }
    }
}

void lunching_go(){
    // 학생들은 인접한 학생들과 신봉 음식이 완전히 같은 경우에만 그룹을 형성
    int dx[4] = {1,0,-1,0};
    int dy[4] = {0,1,0,-1};
    // 그룹 짓기 

    int gr_num[MX][MX] = {};  // 방문 처리와 그룹 넘버 사용
    // int idx = 1;

    queue<pair<int,int>> q;
    vector<pair<int,int>> cands;

    for(int i = 1 ; i <=n; i++){
        for(int j = 1 ; j<=n; j++){
            if(gr_num[i][j]) continue;
            
            q.push({i,j});
            cands.push_back({i,j});
            gr_num[i][j] = GR[i][j];
            
            while(!q.empty()){
                auto cur = q.front(); q.pop();
                // cout << cur.X << ' ' << cur.Y << '\n';
                for(int dir = 0 ; dir< 4;  dir++){
                    int nx = cur.X + dx[dir];
                    int ny = cur.Y + dy[dir];
                    if(nx <= 0 || ny <= 0 || nx >n || ny > n) continue;
                    if( gr_num[nx][ny]  ) continue;
                    if(gr_num[cur.X][cur.Y] != GR[nx][ny]) continue;
                    q.push({nx,ny});
                    cands.push_back({nx,ny});
                    gr_num[nx][ny] = GR[cur.X][cur.Y];
                }
            }
            // idx++;


            // 대표자 선정 - 우선 순위 : 신앙심b 큰 사람, r 작은사람, c 작은 사람
            sort(cands.begin(),cands.end(),[](const pair<int,int>&a, const pair<int,int>&b){
                if(B[a.X][a.Y] != B[b.X][b.Y]) return B[a.X][a.Y] > B[b.X][b.Y];
                if(a.X != b.X) return a.X < b.X;
                return a.Y < b.Y;
            });

            // 대표자에게 1씩 넘김. 대표자 = 그룹원 수 - 1 추가, 그룹원 -= 1
            B[cands[0].X][cands[0].Y] += cands.size();
            for(auto c : cands) B[c.X][c.Y] -=1;

            // for(auto c: cands) cout << c.X << ' ' << c.Y << " | " ;
            // cout << '\n';

            int whatfood = gr_num[cands[0].X][cands[0].Y];
            int f2n = food2num(whatfood);
            ceos[f2n].push_back({cands[0].X,cands[0].Y});

            cands.clear();


        }
    }

    
    // // 신앙심 체크 test
    // for(int i = 1 ; i <=n; i++){
    //     for(int j = 1; j <=n; j++){
    //         cout << B[i][j];
    //         bool ceo_chk = false;
    //         for(int k =1 ; k <=3; k ++){
    //             for(auto c : ceos[k]) {
    //                 if(c.X == i && c.Y == j) ceo_chk = 1;

    //             }
            
    //         }
    //         if(ceo_chk) cout << '*';
    //         cout << ' ';
    //     }
    //     cout << '\n';
    // }
    //     cout << '\n';

    // 대표자 순서 체크
    // for(auto ceo : ceos) cout << ceo.X << ' ' <<ceo.Y << '\n';

    // print_board(gr_num);
}


void evening_go(){



    for(int k =1 ; k <=3; k ++) {
        sort(ceos[k].begin(),ceos[k].end(),[](const pair<int,int>& a,const pair<int,int>& b ){
            if(B[a.X][a.Y] != B[b.X][b.Y]) return B[a.X][a.Y] > B[b.X][b.Y];
            if(a.X != b.X) return a.X < b.X;
            return a.Y < b.Y;
        });
        // for(auto ceo : ceos[k]) cout << ceo.X << " "  <<ceo.Y << " | ";
        // cout << '\n';
    }

    // vector<pair<int,int>> cands;
    for(int k =1 ; k <= 3;  k++){
        for(auto ceo : ceos[k]) ceos_seq.push_back({ceo.X,ceo.Y});
    }

    // // 삭제 
    for(int k = 1 ; k <= 3; k++) ceos[k].clear();
}


void spread_go(){
    
    // 방향 정하기 
    // 0 : 위 |||||| 1 : 아래 ||||| 2: 왼 |||| 3: 오른
    int dx[4] = {-1,1,0,0};
    int dy[4] = {0,0,-1,1};

    bool attacked[MX][MX] = {};
    for(auto cand : ceos_seq){
        if(attacked[cand.X][cand.Y]) continue;
        // x, b_dir 설정
        int cur_B =  B[cand.X][cand.Y];
        int x = cur_B - 1;      // 간절함.
        int b_dir = cur_B % 4;
        B[cand.X][cand.Y] = 1;  // 

        int nx = cand.X ;
        int ny = cand.Y ;
        while(true){
            nx += dx[b_dir];
            ny += dy[b_dir];
            if(nx <= 0 || ny <= 0 || nx > n || ny > n) break;
            if(x == 0) break;
            if(GR[nx][ny] == GR[cand.X][cand.Y]) continue;
            int y = B[nx][ny];
            // 강한 전파 
            if(x > y) {
                GR[nx][ny] = GR[cand.X][cand.Y];
                x -= (y+1);
                B[nx][ny] +=1;
                attacked[nx][ny] =1;
            }
            // 약한 전파
            else{
                // 공통되게 하려면?
                // int tmp = GR[cand.X][cand.Y];
                int tmp = food2sum(GR[cand.X][cand.Y],GR[nx][ny]);
                GR[nx][ny] = tmp;
                B[nx][ny] += x;
                x = 0;
                attacked[nx][ny] =1;

                break;
            }
        }

        // // ############
        // for(int i = 1; i <=n ; i++){
        //     for(int j = 1; j <=n; j++){
        //         cout << B[i][j];
        //         if(cand.X == i && cand.Y == j) cout <<'*';
        //         cout << ' ';
        //     }
        //     cout << '\n';
        // }
        // cout << '\n';

        // // ############
    }

    ceos_seq.clear();

}

void print_ans(){
    // 민트초코우, 민트초코, 민트우유, 초코우유, 우유, 초코, 민트의 순서로 공백을 사이에 두고 출력

    int sum[300] = {};
    for(int i = 1 ; i <=n ; i++){
        for(int j = 1 ; j <=n; j++){
            sum[GR[i][j]] += B[i][j];
        }
    }
    cout << sum['T' + 'C' + 'M'] << ' ' ;
    cout << sum['T' + 'C'] << ' ' << sum['T' + 'M'] << ' ' << sum['C' + 'M'] << ' ';
    cout << sum['M'] << ' ' << sum['C'] << ' ' << sum['T'];
    cout << '\n';
}
int main(void){
    cin.tie(0);
    ios::sync_with_stdio(0);
    
    cin >> n >> t;

    for(int i = 1; i <=n;i ++){
        for(int j = 1 ; j <=n ; j++){
            char tmp;
            cin >> tmp;
            GR[i][j] = tmp;
        }
    }
    // print_board(GR);
    for(int i = 1 ; i <=n; i++){
        for(int j = 1;  j<=n; j++){
            cin >> B[i][j];
        }
    }
    // print_board(B);


    for(int day = 1 ; day <=t; day++){

        // step 1 아침시간
        morning_go();
        // print_board(B);

        // step 2 점심시간
        lunching_go();
        

        // step 3 저녁시간
        evening_go();

        
        spread_go();
        // step 5 총합
        print_ans();


        // break;
    }





}

void print_board(int arr[MX][MX]){
    for(int i = 1 ; i <=n ; i++){

        for(int j = 1 ; j<=n ;j++){

            cout << arr[i][j] << ' ';
        }
        cout << '\n';
    }
    cout << '\n';
}