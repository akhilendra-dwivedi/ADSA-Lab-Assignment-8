#include<stdio.h>
#include<stdlib.h>
int main(){
    int n;
    printf("Enter the size of array:-\t");
    scanf("%d",&n);
    int *a=(int *)malloc(sizeof(int)*n);
    printf("Enter the array:-\t");
    for(int i=0;i<n;i++){
        scanf("%d",&a[i]);
    }
    int p;
    printf("Enter partial sotring number:-");
    scanf("%d",&p);
    int i=0,j=0;
    for(;i<n-p;i++){
        int indx=i;
        for(j=i+1;j<n;j++){
            if(a[j]<a[indx]){
                indx=j;
            }
        }
        int t=a[i];
        a[i]=a[indx];
        a[indx]=t;
        for(int k=0;k<n;k++)printf("%d\t",a[k]);
        printf("\n");
    }
}