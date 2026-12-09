

using MyQueue = queue<uint64_t>;

struct Arbitration
{
	MyQueue &d_queueA;
	MyQueue &d_queueB;
	Arbitration(MyQueue &a, MyQueue &b):d_queueA(a), d_queueB(b){}
	void run();
	bool streamorQueue(MyQueue &q, uint64_t seqA, uint64_t seqB, uint64_t &lastSeq)
};

bool Arbitration::streamorQueue(MyQueue &q, uint64_t seqA, uint64_t seqB, uint64_t &lastSeq)
{
	bool drainQueue=false;
	f(seqA == lastSeq+1)
		{
			lastSeq = seqA;
			drainQueue=(q.empty() == false);
		}
		else if (seqB == lastSeq+1)
		{
			lastSeq = seqB;
			drainQueue=(q.empty() == false);
		}
	else
	{
		q.push_back(seqA);
		if(q.size()>5)
		{
			drainQueue=true;
		}
	}
	return drainQueue;
}

void Arbitration::run()
{
	uint64_t lastSeq=0,seqA=0,seqB=0;
	while(true)
	{
		if(d_queueA.empty() && d_queueB.empty())
			break;
		if(!d_queueA.empty()) 
		{
			seqA = d_queueA.front();
			d_queueA.pop();
		}
		if(!d_queueB.empty()) 
		{
			seqB = d_queueB.front();
			d_queueB.pop();
		}
		if(streamorQueue(q,seqA,seqB,lastSeq)==true)
		{
			while(q.empty() == false)
			{
				seqA=seqB=q.front();
				q.pop();
				streamorQueue(q,seqA,seqB,lastSeq);
			}
		}
	
	}
	}

}
