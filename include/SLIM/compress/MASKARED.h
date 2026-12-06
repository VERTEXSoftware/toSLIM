// ┌──────────────────────────────────┐
// │            __          _   _  _  │
// │ |\/|  /\  (_  |/  /\  |_) |_ | \ │
// │ |  | /--\ __) |\ /--\ | \ |_ |_/ │
// │ Sleptsov compression algorithm   │
// └──────────────────────────────────┘
// SPDX-License-Identifier: MIT
// MASKARED compression algorithm for C/C++
// Version: 1.4.0.0
// Copyright (C) 2026 Sleptsov Vladimir 
// https://github.com/VERTEXSoftware


#ifndef SLEP_MASKARED_H
#define SLEP_MASKARED_H

#define MASKARED_VER_MAJOR  1
#define MASKARED_VER_MINOR  4
#define MASKARED_VER_BUGFIX 0
#define MASKARED_VER_HOTFIX 0

#define MASKARED_VER ((MASKARED_VER_MAJOR << 24) | (MASKARED_VER_MINOR << 16) | (MASKARED_VER_BUGFIX << 8) | (MASKARED_VER_HOTFIX))

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <cstdint>

	typedef enum {
		SL_OK 					= 0,
		SL_ERROR_INVALID_PARAM 	= 1,
		SL_ERROR_DATA 			= 2

	} MASKARED_RESULT;

	extern uint32_t        MASKARED_VERSION		    ();

	extern MASKARED_RESULT MASKARED_SIZE_CALC		(uint8_t* buf, uint32_t size, uint32_t* sizec, uint8_t mask = 0x00u);

	extern MASKARED_RESULT MASKARED_ENCODE		    (uint8_t* buf, uint32_t size, uint8_t* bufc, uint32_t* sizec);
	extern MASKARED_RESULT MASKARED_DECODE		    (uint8_t* buf, uint32_t size, uint8_t* bufd, uint32_t  sized);


#ifdef __cplusplus
}
#endif

#ifdef SLEP_MASKARED_IMP

uint32_t MASKARED_VERSION(){ return MASKARED_VER; }

#ifdef SLEP_MASKARED_EXP

static constexpr uint8_t MASKARED_PCTABLE[0x100u] = {
    0x00, 0x01, 0x01, 0x02, 0x01, 0x02, 0x02, 0x03, 0x01, 0x02, 0x02, 0x03, 0x02, 0x03, 0x03, 0x04, 
    0x01, 0x02, 0x02, 0x03, 0x02, 0x03, 0x03, 0x04, 0x02, 0x03, 0x03, 0x04, 0x03, 0x04, 0x04, 0x05, 
    0x01, 0x02, 0x02, 0x03, 0x02, 0x03, 0x03, 0x04, 0x02, 0x03, 0x03, 0x04, 0x03, 0x04, 0x04, 0x05, 
    0x02, 0x03, 0x03, 0x04, 0x03, 0x04, 0x04, 0x05, 0x03, 0x04, 0x04, 0x05, 0x04, 0x05, 0x05, 0x06, 
    0x01, 0x02, 0x02, 0x03, 0x02, 0x03, 0x03, 0x04, 0x02, 0x03, 0x03, 0x04, 0x03, 0x04, 0x04, 0x05, 
    0x02, 0x03, 0x03, 0x04, 0x03, 0x04, 0x04, 0x05, 0x03, 0x04, 0x04, 0x05, 0x04, 0x05, 0x05, 0x06, 
    0x02, 0x03, 0x03, 0x04, 0x03, 0x04, 0x04, 0x05, 0x03, 0x04, 0x04, 0x05, 0x04, 0x05, 0x05, 0x06, 
    0x03, 0x04, 0x04, 0x05, 0x04, 0x05, 0x05, 0x06, 0x04, 0x05, 0x05, 0x06, 0x05, 0x06, 0x06, 0x07, 
    0x01, 0x02, 0x02, 0x03, 0x02, 0x03, 0x03, 0x04, 0x02, 0x03, 0x03, 0x04, 0x03, 0x04, 0x04, 0x05, 
    0x02, 0x03, 0x03, 0x04, 0x03, 0x04, 0x04, 0x05, 0x03, 0x04, 0x04, 0x05, 0x04, 0x05, 0x05, 0x06, 
    0x02, 0x03, 0x03, 0x04, 0x03, 0x04, 0x04, 0x05, 0x03, 0x04, 0x04, 0x05, 0x04, 0x05, 0x05, 0x06, 
    0x03, 0x04, 0x04, 0x05, 0x04, 0x05, 0x05, 0x06, 0x04, 0x05, 0x05, 0x06, 0x05, 0x06, 0x06, 0x07, 
    0x02, 0x03, 0x03, 0x04, 0x03, 0x04, 0x04, 0x05, 0x03, 0x04, 0x04, 0x05, 0x04, 0x05, 0x05, 0x06, 
    0x03, 0x04, 0x04, 0x05, 0x04, 0x05, 0x05, 0x06, 0x04, 0x05, 0x05, 0x06, 0x05, 0x06, 0x06, 0x07, 
    0x03, 0x04, 0x04, 0x05, 0x04, 0x05, 0x05, 0x06, 0x04, 0x05, 0x05, 0x06, 0x05, 0x06, 0x06, 0x07, 
    0x04, 0x05, 0x05, 0x06, 0x05, 0x06, 0x06, 0x07, 0x05, 0x06, 0x06, 0x07, 0x06, 0x07, 0x07, 0x08,
};


MASKARED_RESULT MASKARED_ENCODE(uint8_t* buf, uint32_t size, uint8_t* bufc, uint32_t* sizec) {

    if (buf == NULL || bufc == NULL || sizec == NULL || size == 0x00u) { return MASKARED_RESULT::SL_ERROR_INVALID_PARAM; }

    const uint8_t*  end   = buf + size;
    uint8_t*        pstr  = bufc + 0x02u;
    uint8_t         move  = 0x00u;
    uint8_t         accum = 0x00u;
    uint8_t         mask  = 0xFFu;
    uint32_t        step  = 0x00u;
    uint8_t         chrt  = 0x00u;
    uint8_t         first = 0x00u;

    uint8_t         hist[0x100u]{};
    uint8_t*        histend = hist;

    for (const uint8_t* p = buf; p < end; ++p) {
        *(hist + *p) = 0x01u;
    }
    for (uint16_t i = 0x00u; i < 0x100u; ++i) {
        if (*(hist + i) == 0x01u) {
            *histend++ = uint8_t(i);
        }
    }

    const uint8_t first0    = *buf;

    uint8_t best_pcmask     = *(MASKARED_PCTABLE + mask);
    uint8_t best_pcmask_tmp_l = 0x00u;
    uint8_t best_pcmask_tmp_r = 0x00u;

    for (uint8_t m = 0x00u; m < 0x80u; ++m) {

        uint8_t mask_tmp = 0x00u;
        first = first0 + m;

        for (const uint8_t* p = hist; p < histend; ++p) {
            mask_tmp |= first ^ (*p + m);
        }

        best_pcmask_tmp_l = *(MASKARED_PCTABLE + mask_tmp);

        if (best_pcmask_tmp_l < best_pcmask) {
            mask        = mask_tmp;
            move        = m;
            best_pcmask = best_pcmask_tmp_l;
            if (mask == 0x00u) { break; }
        }
    }


    if (mask != 0x00u) {
        for (uint8_t m = 0x00u; m < 64; ++m) {

            first = first0 - m;

            uint8_t state_l       = m;
            uint8_t state_r       = m;
            uint8_t mask_tmp_l    = 0x00u;
            uint8_t mask_tmp_r    = 0x00u;

            uint8_t prev_orig   = first0;
            uint8_t orig        = 0x00u;

            for (const uint8_t* p = buf + 0x01u; p < end; ++p) {
                orig = *p;

                mask_tmp_l |= first ^ (orig - state_l);
                mask_tmp_r |= first ^ (orig - state_r);

                if (orig < prev_orig) { state_l += 0x01u; }
                if (orig > prev_orig) { state_r += 0x01u; }

                prev_orig = orig;

                best_pcmask_tmp_l = *(MASKARED_PCTABLE + mask_tmp_l);
                best_pcmask_tmp_r = *(MASKARED_PCTABLE + mask_tmp_r);

            }

            if (best_pcmask_tmp_l < best_pcmask) {
                mask        = mask_tmp_l;
                move        = m + 0x80u;
                best_pcmask = best_pcmask_tmp_l;
                if (mask == 0x00u) { break; }
            }

            if (best_pcmask_tmp_r < best_pcmask) {
                mask        = mask_tmp_r;
                move        = m + 0xC0u;
                best_pcmask = best_pcmask_tmp_r;
                if (mask == 0x00u) { break; }
            }
        }
    }

    const bool smode  = (move >= 0x80u);
    const bool smode2 = (move >= 0xC0u);
    uint8_t state     = smode ? uint8_t(move - (smode2 ? 0xC0u : 0x80u)) : move;


    first = smode ? uint8_t(first0 - state) : uint8_t(first0 + state);

    for (uint8_t bit = 0x80u; bit > 0x00u; bit >>= 0x01u) {
        if (!(mask & bit)) {
            if (first & bit) {
                accum |= (0x80u >> step);
            }
            ++step;
        }
    }

    const uint32_t total = size * (0x08u - step);

    *sizec = (step + total + 0x17u) >> 0x03u;
    *bufc  = move;
    *(bufc + 0x01u) = mask;
    *pstr = accum;

    if (smode) {
        
        uint8_t prev_orig   = 0x00u;
        uint8_t orig        = 0x00u;

        for (const uint8_t* p = buf; p < end; ++p) {
            orig = *p;
            chrt = uint8_t(orig - state);

            if (p != buf) {
               state  += uint8_t(smode2?(orig > prev_orig):(orig < prev_orig));
            }

            prev_orig = orig;

            for (uint8_t bit = 0x80u; bit > 0x00u; bit >>= 0x01u) {
                if (mask & bit) {
                    if (chrt & bit) {
                        *pstr |= (0x80u >> (step & 0x07u));
                    }
                    pstr += !(++step & 0x07u);
                }
            }
        }
    } else {
        for (uint8_t* p = buf; p < end; ++p) {
            chrt = uint8_t(*p + move);
            for (uint8_t bit = 0x80u; bit > 0x00u; bit >>= 0x01u) {
                if (mask & bit) {
                    if (chrt & bit) {
                        *pstr |= (0x80u >> (step & 0x07u));
                    }
                    pstr += !(++step & 0x07u);
                }
            }
        }
    }

    uint32_t pos_tail = *sizec;
    while (pos_tail > 0x01u && *(bufc + pos_tail - 0x01u) == 0x00u) { 
        --pos_tail; 
    }
    *sizec = pos_tail;

    return MASKARED_RESULT::SL_OK;
}


MASKARED_RESULT MASKARED_DECODE(uint8_t* buf, uint32_t size, uint8_t* bufd, uint32_t sized) {

    if (buf == NULL || bufd == NULL || size == 0x00u || sized == 0x00u) {return MASKARED_RESULT::SL_ERROR_INVALID_PARAM;}

    uint8_t*       pstr = buf + 0x02u;
    const uint8_t* endp = buf + size;
    const uint8_t* endd = bufd + sized;

    const uint8_t move  = *buf;
    const uint8_t mask  = (size >= 0x02u) ? *(buf + 0x01u) : 0x00u;
    const uint8_t accum = (pstr < endp) ? *pstr : 0x00u;

    uint32_t step       = 0x00u;
    uint8_t  chr        = 0x00u;
    uint8_t  chrt       = 0x00u;

    const bool smode    = (move >= 0x80u);
    const bool smode2   = (move >= 0xC0u);

    uint8_t state       =  smode ? uint8_t(move - (smode2 ? 0xC0u : 0x80u)) : move;

    if (mask == 0xFFu) {
        for (uint8_t* d = bufd, *p = pstr; d != endd && p != endp; ++d, ++p) { *d = *p; }
        return MASKARED_RESULT::SL_OK;
    }

    for (uint8_t bit = 0x80u; bit > 0x00u; bit >>= 0x01u) {
        if (!(mask & bit)) {
            if (accum & (0x80u >> step)) { chr |= bit; }
            ++step;
        }
    }

    if (smode) {
        uint8_t prev_orig   = 0x00u;
        uint8_t orig        = 0x00u;

        for (uint8_t* d = bufd; d < endd; ++d) {
            chrt = chr;
            if(pstr < endp){
                for (uint8_t bit = 0x80u; bit > 0x00u; bit >>= 0x01u) {
                    if (pstr >= endp){break;}
                    if (mask & bit) {
                        if (*pstr & (0x80u >> (step & 0x07u))) { 
                            chrt |= bit; 
                        }
                        pstr += !(++step & 0x07u); 
                    }
                }
            }
            orig = chrt + state;
            *d = orig;
            if ((d != bufd)) { 
                state += uint8_t(smode2?(orig > prev_orig):(orig < prev_orig)); 
            }
            prev_orig = orig;
        }
    }else{
        for (uint8_t* d = bufd; d < endd; ++d) {
            chrt = chr;
            if(pstr < endp){
                for (uint8_t bit = 0x80u; bit > 0x00u; bit >>= 0x01u) {
                    if (pstr >= endp){break;}
                    if (mask & bit) {
                        if (*pstr & (0x80u >> (step & 0x07u))) { 
                            chrt |= bit; 
                        }
                        pstr += !(++step & 0x07u); 
                    }
                }
            }
            *d = chrt-move;
        }
    }

    return MASKARED_RESULT::SL_OK;
}

#else


MASKARED_RESULT MASKARED_ENCODE(uint8_t* buf, uint32_t size, uint8_t* bufc, uint32_t* sizec) {

    if (buf == NULL || bufc == NULL  || size == 0x00u) { return MASKARED_RESULT::SL_ERROR_INVALID_PARAM; }

	uint8_t* pstr		= bufc + 0x01u;
	const uint8_t first = *buf;
	const uint8_t* end	= buf + size;
	uint8_t mask		= 0x00u;
	uint8_t accum		= 0x00u;
	uint32_t step		= 0x00u;

	for (uint8_t* p = buf + 0x01u; p < end && mask != 0xFFu; ++p) {
		mask |= (first ^ *p);
	}

	for (uint8_t bit = 0x80u; bit > 0x00u; bit >>= 0x01u) {
		if (!(mask & bit)) {
			if (first & bit) {
				accum |= (0x80u >> step);
			}
			++step;
		}
	}

	uint32_t total = size * (0x08u - step);
	*sizec = (step + total + 0x0Fu) >> 0x03u;

	*bufc = mask;
	*pstr = accum;

	for (uint8_t *c, *p = buf; p < end; ++p) {
		for (uint8_t bit = 0x80u; bit > 0x00u; bit >>= 0x01u) {
			if (mask & bit) {
				if (*p & bit) {
					c = pstr + (step >> 0x03u);
					*c |= (0x80u >> (step & 0x07u));
				}
				++step;
			}
		}
	}

	//Tails remover
    uint32_t pos_tail = *sizec;
    while (pos_tail > 0x01u && *(bufc + pos_tail - 0x01u) == 0x00u) {
        --pos_tail;
    }
    *sizec = pos_tail;

    return MASKARED_RESULT::SL_OK;
}


MASKARED_RESULT MASKARED_DECODE(uint8_t* buf, uint32_t size, uint8_t* bufd, uint32_t sized) {

    if (buf == NULL || bufd == NULL  || size == 0x00u || sized == 0x00u) { return MASKARED_RESULT::SL_ERROR_INVALID_PARAM; }

	uint8_t* pstr		= buf + 0x01u;
	const uint8_t mask	= *buf;
	const uint8_t accum = *pstr;
	const uint8_t* endd = bufd + sized;
	const uint8_t* endp = buf + size;
	uint8_t  chr		= 0x00u;
	uint32_t step		= 0x00u;

	for (uint8_t bit = 0x80u; bit > 0x00u; bit >>= 0x01u) {
		if (!(mask & bit)) {
			if ((accum << step) & 0x80u) {
				chr |= bit;
			}
			++step;
		}
	}

	for (uint8_t* d = bufd, *p = pstr; d < endd; ++d) {
		*d = chr;
		for (uint8_t bit = 0x80u; bit > 0x00u && p < endp; bit >>= 0x01u) {
			if (mask & bit) {
				if (*p & (0x80u >> (step & 0x07u))) { *d |= bit; }
				p = pstr + (++step >> 0x03u);
			}
		}
	}

    return MASKARED_RESULT::SL_OK;
}

#endif // SLEP_MASKARED_EXP
#endif // SLEP_MASKARED_IMP 
#endif // SLEP_MASKARED_H