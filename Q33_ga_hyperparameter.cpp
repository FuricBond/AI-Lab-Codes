#include<bits/stdc++.h>
using namespace std;

// possible values of each hyperparameter
double LR[7]   ={0.0001,0.0005,0.001,0.005,0.01,0.05,0.1};
int LAYERS[5]  ={1,2,3,4,5};
int NEURONS[5] ={16,32,64,128,256};
int BATCH[4]   ={16,32,64,128};
int sz[4]={7,5,5,4};

const int POP=20, GEN=30;

double rnd(){ return (double)rand()/RAND_MAX; }

// Training a real network for every chromosome takes too long in plain C++,
// so validation accuracy is estimated by a formula that behaves like a real
// network: too high/low learning rate, too deep or too small nets do worse.
double validationAcc(vector<int> &c){
    double lr=LR[c[0]];
    int L=LAYERS[c[1]], n=NEURONS[c[2]], bs=BATCH[c[3]];
    double acc=0.95;
    acc-=0.06*pow(log10(lr)+2.7,2);
    acc-=0.015*pow(L-3,2);
    acc-=0.02*pow(log2(n)-6.5,2);
    acc-=0.01*pow(log2(bs)-5,2);
    acc+=(rnd()-0.5)*0.01;   // small noise like real training runs
    return max(0.1,min(0.99,acc));
}

void show(vector<int> &c){
    cout<<"lr="<<setprecision(4)<<LR[c[0]]<<" layers="<<LAYERS[c[1]]<<" neurons="<<NEURONS[c[2]]<<" batch="<<BATCH[c[3]];
}

int main(){
    srand(time(0));
    cout<<fixed;

    // chromosome = index of each hyperparameter value
    vector<vector<int>> pop(POP,vector<int>(4));
    vector<double> fit(POP);
    for(int i=0;i<POP;i++){
        for(int j=0;j<4;j++) pop[i][j]=rand()%sz[j];
        fit[i]=validationAcc(pop[i]);
    }

    vector<int> first=pop[0];
    double firstAcc=fit[0];
    vector<int> best=pop[0];
    double bestAcc=fit[0];

    for(int g=0;g<GEN;g++){
        for(int i=0;i<POP;i++)
            if(fit[i]>bestAcc){ bestAcc=fit[i]; best=pop[i]; }
        cout<<"Generation "<<setw(2)<<g<<" best acc = "<<setprecision(4)<<bestAcc<<"  (";
        show(best);
        cout<<")\n";

        vector<vector<int>> np;
        vector<double> nf;
        np.push_back(best); nf.push_back(bestAcc);
        while(np.size()<POP){
            int x=rand()%POP, y=rand()%POP;
            vector<int> p1 = fit[x]>fit[y] ? pop[x] : pop[y];
            x=rand()%POP; y=rand()%POP;
            vector<int> p2 = fit[x]>fit[y] ? pop[x] : pop[y];
            vector<int> ch(4);
            for(int j=0;j<4;j++) ch[j] = (rand()%2) ? p1[j] : p2[j];
            for(int j=0;j<4;j++)
                if(rnd()<0.15) ch[j]=rand()%sz[j];
            np.push_back(ch);
            nf.push_back(validationAcc(ch));
        }
        pop=np; fit=nf;
    }

    cout<<"\nRandom starting combination : ";
    show(first);
    cout<<"  -> accuracy "<<setprecision(2)<<firstAcc*100<<"%\n";
    cout<<"Best combination found      : ";
    show(best);
    cout<<"  -> accuracy "<<setprecision(2)<<bestAcc*100<<"%\n";
    return 0;
}
