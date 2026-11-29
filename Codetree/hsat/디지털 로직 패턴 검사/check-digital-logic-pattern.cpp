/*
    Main Logic
        

        해시 이용한 풀이 -> x
            이유는 내 풀이에서 um 에 저장하는데, 그 갯수는 k() * 10^6  최소 string은 32b 이므로  메모리 초과 
            
        인덱스  + 정렬 을 이용해서 메모리 초과 해결 
*/

#include<bits/stdc++.h>
using namespace std;



const bool STABLE = 0;
const bool DISTABLE = 1;


string s;
int k,m;

int cnt ;
bool ans = STABLE;

unordered_map<string,int> um;

bool cmp(int a,int b){
    // 인덱스 a 부터, a+k  < 인덱스 b ~ b+k  인지  확인
    // return 값 음수 : 사전순 a,b  / 양수 : 같음. / 사전순 b,a
    return s.compare(a,k,s,b,k) < 0 ;   
}

int main(void){
    cin.tie(0);
    ios::sync_with_stdio(0);
    

    cin >> s;
    cin >> k >> m;

    vector<int> idxs;
    idxs.resize((int)s.size() - k + 1);
    for(int i = 0; i < (int)s.size()-k+1; i++) idxs[i] = i;

    sort(idxs.begin(),idxs.end(),cmp);


    
    // m 값 넘는지 확인 

    cnt ++;     // 첫번째 자동 포함
    for(int i = 1; i < (int)idxs.size(); i++){
        if(s.compare(idxs[i],k,s,idxs[i-1],k) == 0){
            cnt ++;
            if(cnt < m) continue;
            ans = DISTABLE;
            break;
        } else{
            cnt = 1;
        }
    }


    cout << ans ;
}