/*
 1. Start with a list of numbers from 2 to n
 2. Mark multiples of prime number starting from 2 as composite
 3. The remaining unmarked numbers are primes


*/


// TC ---> O(nloglogn) almost linear( O(n) )
// SC ---> O(n)
#include<bits/stdc++.h>
using namespace std;


vector<bool> sieve(int n)
{
	vector<bool>is_prime(n+1 , true);
	is_prime[0] = is_prime[1] = false;

	for(int i = 2 ; i<=n ; i++)
	{
		if(is_prime[i])
		{
			for(int j = 2*i ; j <=n ; j = j + i)
			{
				is_prime[j] = false;
			}
		}
	}
	return is_prime;

}




/*

Different optimizations of Sieve
----------------------------------
*/



/*

Standard Sieve has 2 limitations

1. Memory access patterns are cach inefficient
2. Memory usage becomes problematic for very large n(e.g n > 10^8)

*/



// Solution 1 ---> Sieving only upto sqrt(n)
//------------------------------------------

vector<bool> sieve_sqrt(int n)
{
	vector<bool>is_prime(n+1 , true);
	is_prime[0] = is_prime[1] = false;

	for(int i = 2 ; i * i<=n ; i++)
	{
		if(is_prime[i])
		{
			for(int j = i*i ; j <=n ; j = j + i)
			{
				is_prime[j] = false;
			}
		}
	}
	return is_prime;

}


// Solution 2 ---> Odd-Only Sieve

/*
All even numbers > 2 is composite

Handle even numbers seperately
Only process odd numbers in the sieve
Reduces memory usage by half

*/


vector<bool> sieve_odd_only(int n)
{
	vector<bool>is_prime(n+1 , true);
	is_prime[0] = is_prime[1] = false;

	// Handle even numbers
	for(int j = 4 ; j <=n ; j+=2)
	{
		is_prime[j] = false;
	}


	// Check Odd numberss
	for(int i = 3 ; i * i <=n ; i+=2)
	{
		if(is_prime[i])
		{
			for(int j = i*i ; j <=n ; j += 2*i)
			{
				is_prime[j] = false;
			}
		}
	}
	return is_prime;

}





/*

Enhanced Sieve of Eratosthenes

*/




/*

1. Modified Sieve for prime factorization

Standard Sieve can be enhanced to store the smallest prime factirs(SPF) for each number. This allows:
	---> Instant primality checks(sieve[x] == 0 means x is prime)
	---> Efficient Factorization by repeatedly dividing sieve[x]


0 0 0 0 2 0 2 0 2 3 2 
*/


vector<int> preprocess_sieve(int n)
{
	vector<int> sieve(n+1 , 0);

	for(int x = 2 ; x <= n ; x++)
	{
		if(sieve[x] != 0) continue; // Not Prime
		for(int i = 1LL * x * x ; i<=n ; i += x)
		{
			if(sieve[i] == 0)
				sieve[i] = x; // Mark smalles Prime factor
		}
	}
	return sieve;
}



/*

Factorizing Numers using Sieve

Given the sieve array Factorizing any number k<=n takes O(logk) time

2 2 3 

*/

vector<int> factorize(int k, const vector<int>& sieve)
{
	vector<int>factors;
	while(sieve[k] != 0) // while K is composit
	{
		factors.push_back(sieve[k]);
		k = k / sieve[k];
	}
	if(k > 1)
		factors.push_back(k); // add remaining prime
	return factors;
}






/*

2. Sum of Divisors Sieve ( O (n logn ))

Problem : For all numbers from 1 to n, compute the sum of their divisors

*/


vector<int> sum_of_divisors(int n)
{
	
}







int main()
{
 int n;
 cin>>n;
 vector<int>res = preprocess_sieve(n);
 vector<int>v = factorize(12, res);
 for(auto u : v)
 {
 	cout<<u<<" ";
 }
}