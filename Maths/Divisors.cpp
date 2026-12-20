#include<bits/stdc++.h>
using namespace std;



// 1. Find The Divisors

/*

// Brute force method to find the divisors of number n,  TC ---> O(n)
// Works for n <= 10 ^ 6
//Too slow for CP when n <= 10 ^ 12


int main()
{
	vector<int>divisors;
	int n;
	cin>>n;

	for(int i = 1 ; i<=n ; i++)
	{
		if(n % i == 0)
			divisors.push_back(i);
	}

	for(auto u : divisors)
	{
		cout<<u<<" ";
	}
}

*/



/*
// Optimal method to find the divisors of number n,  TC ---> O(n)
// Works for n <= 10 ^ 12


int main()
{
	vector<long long>divisors;
	long long n;
	cin>>n;

	for(long long int i = 1 ; i*i <= n ; i++)
	{
		if(n % i == 0)
		{
			divisors.push_back(i);
			if(i * i != n)
			{
				divisors.push_back(n/i);
			}
		}
	}

	for(auto u : divisors)
	{
		cout<<u<<" ";
	}
}

*/


//2. Count number of Divisors

long long countDivisors(long long n)
{
	long long ans = 1;

	for(long long i = 2 ; i*i <= n ; i++)
	{
		int cnt = 0;
		while(n % i == 0)
		{
			n = n / i;
			cnt++;
		}
		ans = ans * (cnt + 1);
	}
	if(n > 1)
			ans = ans * 2; // for the remaining prime

	return ans;
}

int main()
{
	long long n;
	cin>>n;
	int res = countDivisors(n);
	cout<<res<<endl;
}