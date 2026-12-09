// {start,end},{start,end}

struct JobSort
{
	using TimePair = pair<uint64_t,uint64_t>;
	using TimeDuration = vector<TimePair>;
	void sortDuration(TimeDuration &dur)
	{ 
		std::sort(dur.begin(),dur.end(),[](auto &val1, auto &val2){
			return (dur1.first < dur2.first);});
		copy(dur.begin(), dur.end(), ostream_iterator<TimePair>(cout,"\n"));
		vector<queue<TimePair>> cpuQueueSimulation(4);
		 uint64_t curIndx=0;
		for(auto &job:dur)
		{
			uint64_t count = cpuQueueSimulation.size();
			while(count > 0)
			{
				auto &curCpu = cpuQueueSimulation[curIndx];
				if(curCpu.size() == 0 ||
				job.first > curCpu.back().second)
				{
					curCpu.push(job);
					break;
				}
				curIndx=(curIndx+1)%cpuQueueSimulation.size();
				--count;
			}
			if(count==0)
			{
				//assign to least loaded cpu.
			}

		}
	}
};
