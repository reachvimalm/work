template<uint64_T SIZE>
struct ETFPricing
{
        uint64_t d_etfPrice;
        struct PriceSlot
        {
                atomic<uint64_t> headnum;
                uint64_t d_bid;
                uint64_t d_ask;
                uint64_t d_lastSale;
                atomic<uint64_t> tailnum;
        };
        vector<PriceSlot> d_buffer;
        const uint64_t d_capacity=SIZE;
        uint64_t d_current;
        ETFPricing():d_buffer(SIZE):d_current(0){}

        void writer(uint64_t idx, uint64_t bid, uint64_t ask, uint64_t px)
        {
                auto &slot = d_buffer[idx];
                slot.headnum.fetch_add(std::memory_order_seq_release);
                slot.d_bid=bid;
                slot.d_ask=ask;
                slot.d_lastSale=px;
                slot.tailnum.fetch_add(std::memory_order_seq_release);
        }
        PriceSlot& readSlot()
        {
        }

        void reader()
        {
                uint64_t tries=0;
                while(!stopped)
                {
                        auto &slot = d_buffer[d_current];
                        uint64_t headnum = slot.headnum.load(std::memory_order_seq_acquire);
                        uint64_t bid = slot.d_bid;
                        uint64_t ask = slot.d_ask;
                        uint64_t px = slot.d_lastSale;
                        uint64_t tailnum = slot.tailnum.load(std::memory_order_seq_acquire);
                        if(headnum != tailnum)
                        {
                                if(tries != 1)
                                {
                                       tries=(tries+1)%2;       
                                        continue;
                                }
                        }
                        else

                        d_current= (d_current+1)%SIZE;
                        tries=0;
                        recalcEtf(slot);
                }
        }

};
