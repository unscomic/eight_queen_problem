#include <iostream>
#include<vector>
#include<set>
using namespace std;
class Chessboard{
private:
    int n;
    vector<vector<int>> result;
    void backtrack(vector<int>& path,set<int>& yjudge,set<int>& xaddy,set<int>& xsuby,int n);

public:
    void set_n(int number){
        n=number;
    }
    int get_n(){
        return n;
    }
    void solution(){
        vector<int> path;
        set<int> xaddy,xsuby,yjudge;
        backtrack(path,yjudge,xaddy,xsuby,n);
    }
    void show()const{
        cout<<"一共"<<result.size()<<"个路径"<<endl;
        for(int i=0;i<result.size();i++){
            cout<<"路径"<<i+1<<": ";
            for(int j=0;j<result[i].size();j++){
                cout<<result[i][j]+1<<" ";
            }
            cout<<endl;
        }
    }
};
void Chessboard::backtrack(vector<int>& path,set<int>& yjudge,set<int>& xaddy,set<int>& xsuby,int n){
    if(path.size()==n){//如果路径长度等于n，说明已经走完n层，把path加入结果
        result.push_back(path);
        return;
    }
    for(int y=0;y<n;y++){
        int x=path.size();
        if(yjudge.count(y)>0||xaddy.count(x+y)>0||xsuby.count(x-y)>0){
            continue;//不符合规则，忽略
        }

        //加入路径并更新信息
        path.push_back(y);
        yjudge.insert(y);
        xaddy.insert(x+y);
        xsuby.insert(x-y);

        //进入下一层
        backtrack(path,yjudge,xaddy,xsuby,n);

        //path移除末端路径并更新信息
        path.pop_back();
        yjudge.erase(y);
        xaddy.erase(x+y);
        xsuby.erase(x-y);
    }
}
int main()
{
    Chessboard temp;
    int number;
    cin>>number;
    temp.set_n(number);
    temp.solution();
    temp.show();
    return 0;
}
