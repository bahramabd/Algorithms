#include "the2.h"

// do not add extra libraries here
/*
    arr       : array to be sorted, in order to get points this array should contain be in sorted state before returning
    ascending : true for ascending, false for descending 
    size      : number of elements in the array
*/
void countingSort(std::string* arr,int index,char lower, char upper,int size, int &iter){
    int* countArray=new int[(upper-lower)+2];
    std::string *tempArray=new std::string[size];
    for (int i=0;i<size;i++){
        int charIndex=(arr[i].length()-1 < index) ? 0 : (arr[i][index]-lower)+1;
        countArray[charIndex]++;
        iter++;
    }
    for (int i=1;i<(upper-lower+2);i++){
        countArray[i] += countArray[i-1];
        iter++;
    }
    for (int i=size-1;i>=0;i--){
        int charIndex=(arr[i].length()-1 < index) ? 0 : (arr[i][index]-lower)+1;
        tempArray[countArray[charIndex]-1] = arr[i]; 
        countArray[charIndex]--; 
        iter++;
    }
    for(int i=0;i<size;i++){ 
      arr[i] = tempArray[i];    
      iter++;
    } 
    
    
}
void rev(std::string *arr, int start, int end) 
{ 
    while (start < end) 
    { 
        std::string temp = arr[start];  
        arr[start] = arr[end]; 
        arr[end] = temp; 
        start++; 
        end--; 
    }  
}      

int radix_string_sort(std::string* arr, int size, bool ascending){
    
    int maxIndex=0;
    int iter=0;
    for (int i=0;i<size;i++){
        if (arr[i].length()-1>maxIndex) maxIndex=arr[i].length()-1; 
    }
    for (int i=maxIndex;i>=0;i--){
        countingSort(arr,i,'A','Z',size,iter);
    }
    if (ascending==true) return iter; 
    else {
        rev(arr,0,size-1);
        return iter;
    }
    
}

