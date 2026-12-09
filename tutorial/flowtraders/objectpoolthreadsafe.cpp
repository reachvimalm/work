template<class T, uint64_t SIZE>
struct ObjectPool
{
	struct alignas(64) struct Slot
	{
		T d_val;
		Slot *d_next;
		Slot():d_val(),d_next(nullptr){}
	};
	uint64_t d_capacity=SIZE;
	vector<Slot> d_buf;
	atomic<Slot*> d_head;
	ObjectPool():d_buf(SIZE){
	d_head.store(nullptr);
	init();}
	void init()
	{
		if(SIZE==0)
			return;
		Slot *prev=&d_buf[0];
		d_head.store(&d_buf[0]);
		for(uint64_t i=1;i<SIZE;++i)
		{
			prev->d_next = &d_buf[i];
			prev = &d_buf[i];
		}
	}

	T* acquire()
	{
		Slot *head = d_head.load(memory_order_relaxed);
		if (!head)
			return nullptr;
		Slot *next=head->d_next;
		while(true)
		{
			if(d_head.compare_exchange_weak(head,next))
			{
				break;
			}
			if(head == nullptr)
			{
				return nullptr;
			}
			next=head->d_next;
		}
		return &head->d_val;
	}

	void release(T *val)
	{
		Slot *val1=reinterpret_cast<Slot*>(val);
		Slot *head = d_head.load(memory_order_relaxed);
		while(true)
		{ 
			val1->d_next=head;
			if(d_head.compare_exchange_weak(head, val1))
			{
				break;
			}
		}
	}
};
