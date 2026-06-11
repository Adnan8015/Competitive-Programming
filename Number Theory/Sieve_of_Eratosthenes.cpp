

/*
The Sieve of Eratosthenes is an ancient algorithm for finding all prime numbers up to a given limit "n"

Idea:

Start with a list of numbers from 2 to n

Mark multiples of each prime number starting from 2 as composite

The remaining unmarked numbers are prime


*/


#include<bits/stdc++.h>
using namespace std;




//TC ---> O(nloglogn) almost linear O(n)
//SC ---> O(n)
vector<bool> sieve(int n)
{
	vector<bool> is_prime(n+1, true);
	is_prime[0] = is_prime[1] = false;

	for(int i = 2 ; i <= n ; i++)
	{
		if(is_prime[i])
		{
			for(int j = i * i ; j<=n ; j+= i)
			{
				is_prime[j] = false;
			}
		}
	}
	return is_prime;
}



// Optimizations
//--------------------------------


/*

1. Sieving only upto sqrt(n)

Any composite number "n" must have at least one prime factor <= sprt(n)

Optimization:

===> Only mark multiples of primes up to sqrt(n)
===> All remaining unmarked numbers are autometically prime


Impact:

---> Reduces number of operations by about 50%
---> Maintains same asymptotic complexity O(nloglogn)
---> For n = 10^8; standard sieve checks 100M numbers, optimized version checks 10k primes


*/


vector<bool> sieve_sqrt(int n)
{
	vector<bool> is_prime(n+1, true);
	is_prime[0] = is_prime[1] = false;

	for(int i = 2 ; i*i <= n ; i++)
	{
		if(is_prime[i])
		{
			for(int j = i * i ; j<=n ; j+= i)
			{
				is_prime[j] = false;
			}
		}
	}
	return is_prime;
}



/*

2. Odd-only Sieve

All even numbers > 2 are composit

Optimization:

==> Handle even numbers seperately
==> Only process odd numbers inthe sieve
==> reduces memory usage by half

*/

vector<bool> sieve_odd_only(int n)
{
	vector<bool> is_prime(n+1, true);
	is_prime[0] = is_prime[1] = false;

	for(int j = 4 ; j<n ; j++)
	{
		is_prime[j] = false;
	}

	//Only check odd numbers
	for(int i = 3 ; i*i <= n ; i+=2)
	{
		if(is_prime[i])
		{
			for(int j = i * i ; j<=n ; j+= 2 * i)
			{
				is_prime[j] = false;
			}
		}
	}
	return is_prime;
}





// Enhance Sieve of Eratosthenes
//-------------------------------------


/*

1. Modified Soeve fro Prime Factorization

The standard Sieve of Eratosthenes can be enhanced to store the smallest prime factor (SPF) for each number. This allows:
	---> Instant primality checks (sieve[x] == 0 means x is prime)
	---> Efficient factoerization by repeatedly dividing by sieve[x]

*/


vector<int> preprocess_sieve(int n)
{
	vector<int> sieve(n+1, 0);
	for(int x = 2 ; x <= n ; x++)
	{
		if(sieve[x] != 0) continue; // Not Prime
		for(int i = 2 * x ; i<=n ; i++)
		{
			if(sieve[i] == 0)
				sieve[i] = x; // Marked as smallest prime factor
		}
	}
	return sieve; 
}

// Factorizing Using the Sieve ---> Given the array, factorizing any number k <= n takes O(log k) time:


vector<int> factorize(int k, const vector<int>& sieve)
{
	vector<int> factors;
	while(sieve[k] != 0) // While k is composite
	{
		factors.push_back(sieve[k]);
		k = k / sieve[k];
	}
	if(k > 1) 
		factors.push_back(k); // Add remaining Prime
	return factors;
}








/*

2. Sum of Divisors Sieve( O(n logn))
	
	Problem: For all numbers from 1 to n, comoute the sum of their divisors
*/

vector<int> sum_of_divisors(int n)
{
	vector<int> sumdiv(n + 1, 0);
	for(int i = 1 ; i<=n ; i++)
	{
		for(int j = i ; j <= n ; j += i)
		{
			sumdiv[j] += i; // Add divisor i to all its multiples
		}
	}
	return sumdiv;
}





/*

3. Biggest Prime Divisor Sieve ( O(nloglogn))
	
	Problem: For all numbers from 1 to n, Find their largest prime factor
*/

vector<int> largets_prime_factor(int n)
{
	vector<int>big(n+1, 1);
	big[0] = big[1] = 0;
	for(int i = 2 ; i<=n ; i++)
	{
		if(big[i] == 1) // i is prime
		{
			for(int j = i ; j <= n ; j += i)
			{
				big[j] = i; // Update largest prime factor
			}
		}
	}
	return big;
}


int main()
{
	vector<bool>vanilla_sieve  = sieve(10);
	vector<bool>sqrt_sieve = sieve_sqrt(10);
	vector<bool>odd_sieve = sieve_odd_only(10);
	vector<int>preprocessSieve = preprocess_sieve(100);
	vector<int>fact = factorize(12, s);
	vector<int>sum = sum_of_divisors(12);
	vector<int>largestPrimeFactor = largets_prime_factor(12);

}