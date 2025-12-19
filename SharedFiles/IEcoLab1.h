#ifndef __I_ECOLAB1_H__
#define __I_ECOLAB1_H__

#include "IEcoBase1.h"

/* IEcoLab1 IID = {277FC00C-3562-4096-AFCF-C125B94EEC90} */
#ifndef __IID_IEcoLab1
static const UGUID IID_IEcoLab1 = {0x01, 0x10, {0x27, 0x7F, 0xC0, 0x0C, 0x35, 0x62, 0x40, 0x96, 0xAF, 0xCF, 0xC1, 0x25, 0xB9, 0x4E, 0xEC, 0x90}};
#endif /* __IID_IEcoLab1 */

typedef struct IEcoLab1 *IEcoLab1Ptr_t;

typedef struct IEcoLab1VTbl
{

    /* IEcoUnknown */
    int16_t(ECOCALLMETHOD *QueryInterface)(/* in */ IEcoLab1Ptr_t me, /* in */ const UGUID *riid, /* out */ voidptr_t *ppv);
    uint32_t(ECOCALLMETHOD *AddRef)(/* in */ IEcoLab1Ptr_t me);
    uint32_t(ECOCALLMETHOD *Release)(/* in */ IEcoLab1Ptr_t me);

    /* IEcoLab1 */
    int16_t(ECOCALLMETHOD *cocktailSortInt)(/* in */ IEcoLab1Ptr_t me, /* in */ int *arr, /* in */ uint32_t size);
    int16_t(ECOCALLMETHOD *cocktailSortLong)(/* in */ IEcoLab1Ptr_t me, /* in */ int64_t *arr, /* in */ uint32_t size);
    int16_t(ECOCALLMETHOD *cocktailSortFloat)(/* in */ IEcoLab1Ptr_t me, /* in */ float *arr, /* in */ uint32_t size);
    int16_t(ECOCALLMETHOD *cocktailSortDouble)(/* in */ IEcoLab1Ptr_t me, /* in */ double *arr, /* in */ uint32_t size);
    int16_t(ECOCALLMETHOD *cocktailSortLongDouble)(/* in */ IEcoLab1Ptr_t me, /* in */ long double *arr, /* in */ uint32_t size);

} IEcoLab1VTbl, *IEcoLab1VTblPtr;

interface IEcoLab1
{
    struct IEcoLab1VTbl *pVTbl;
}
IEcoLab1;

#endif /* __I_ECOLAB1_H__ */