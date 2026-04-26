#include "the1.h"

//You may write your own helper functions here
double ab(double i){
    if (i>0) return i;
    if (i<0) return -i;
    else return 0;
}

int partition(unsigned short *arr, long &swap, double& avg_dist, double& max_dist,double &total_dist, int size ){
    unsigned short x=arr[size-1];
    int i=-1; int t; 
    for (int j=0;j<=size-2;j++){   /////////////////////////
        if (arr[j]>=x){
            i++;
            t=arr[i];
            arr[i]=arr[j];
            arr[j]=t;
            swap++;
           if (ab(i-j)>max_dist){
               max_dist=ab(i-j);
           }
            total_dist= total_dist+ab(j-i);
        }
    }
    t=arr[i+1];
    arr[i+1]=arr[size-1];
    arr[size-1]=t;
    swap++;
    total_dist=total_dist+ ab(i+1-size+1);
    if (ab(i+1-size+1)>=max_dist){
        max_dist=ab(i+1-size+1);
    }
    
    return i+1;
}

int partition1(unsigned short* arr, long& swap, double& avg_dist, double& max_dist,double& total_dist, int low, int high) {
    unsigned short pivot = arr[low + (high - low) / 2]; // Choose the middle element as the pivot
    int i = low - 1;
    int j = high + 1;

    while (true) {
        do {
            i++;
        } while (arr[i] > pivot);

        do {
            j--;
        } while (arr[j] < pivot);

        if (i >= j) {
            return j;
        }

       if (i<j){
        unsigned short temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
        swap++;
        total_dist=total_dist+ab(j-i);
        if (ab(j-i)>max_dist) max_dist=ab(i-j);
        }
        else {
            
            return j;
        }
    }
}
int quickSortHelper(unsigned short* arr, long& swap, double& avg_dist, double& max_dist,double& total_dist,bool med, int low, int high) {
    if (low < high) {
        
        
        int call=1;
        int partitionIndex = partition1(arr, swap, avg_dist, max_dist,total_dist, low, high);
        call+=quickSortHelper(arr, swap, avg_dist, max_dist,total_dist,med, low, partitionIndex);
        call+=quickSortHelper(arr, swap, avg_dist, max_dist,total_dist,med, partitionIndex + 1, high);
        return call;
        
    }
    else return 1;
}
int quickSortHelper1(unsigned short* arr, long& swap, double& avg_dist, double& max_dist,double &total_dist,bool med, int size) {
    if (size > 1) {
        int call=1;
        int p=partition(arr,swap,avg_dist,max_dist,total_dist,size);
        call+=quickSortHelper1(arr, swap, avg_dist, max_dist,total_dist,med,p);
        call+=quickSortHelper1(arr+p+1, swap, avg_dist, max_dist,total_dist,med,size-p-1 );
        return call;
    }
    else return 1;
}


int quickSort(unsigned short* arr, long& swap, double& avg_dist, double& max_dist, bool hoare, bool median_of_3, int size){
    if(hoare==false){
        double total_dist=0; avg_dist=0; max_dist=0;
        int b=quickSortHelper1(arr, swap, avg_dist, max_dist,total_dist,median_of_3, size);
        avg_dist=total_dist/swap;
        return b;
    }
    if (hoare==true){
      double total_dist=0; avg_dist=0; max_dist=0;
        int a=quickSortHelper(arr, swap, avg_dist, max_dist,total_dist,median_of_3, 0, size-1 );
        avg_dist=total_dist/swap;
        return a;
    }
    
}



