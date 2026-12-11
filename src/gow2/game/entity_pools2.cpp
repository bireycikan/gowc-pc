#include "gow1/mem/heap.h"

extern "C" {
extern gowc::be<gowc::u32> g_00575200[15];
}

namespace gowc::game {

void entity_pool_free2(u32 i, void* p) { mem::pool_free(ptr<mem::Pool>(u32(g_00575200[i])), p); }

// @gow2 00018654
void entity_pool2_free2(void* p) { entity_pool_free2(2, p); }

// @gow2 00018684
void entity_pool3_free2(void* p) { entity_pool_free2(3, p); }

// @gow2 000186b4
void entity_pool4_free2(void* p) { entity_pool_free2(4, p); }

// @gow2 000186e4
void entity_pool5_free2(void* p) { entity_pool_free2(5, p); }

// @gow2 00018714
void entity_pool6_free2(void* p) { entity_pool_free2(6, p); }

// @gow2 00018744
void entity_pool7_free2(void* p) { entity_pool_free2(7, p); }

// @gow2 00018774
void entity_pool8_free2(void* p) { entity_pool_free2(8, p); }

// @gow2 000187a4
void entity_pool9_free2(void* p) { entity_pool_free2(9, p); }

// @gow2 000187d4
void entity_pool10_free2(void* p) { entity_pool_free2(10, p); }

// @gow2 00018804
void entity_pool11_free2(void* p) { entity_pool_free2(11, p); }

// @gow2 00018834
void entity_pool12_free2(void* p) { entity_pool_free2(12, p); }

// @gow2 00018864
void entity_pool13_free2(void* p) { entity_pool_free2(13, p); }

}
