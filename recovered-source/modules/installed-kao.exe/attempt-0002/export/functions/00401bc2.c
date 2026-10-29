/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401bc2 thunk_FUN_0043b1e0
 * Signature and identifiers may be inferred. Body: 00401bc2-00401bc6
 * Decompiler message: 
 */

void thunk_FUN_0043b1e0(float *param_1)

{
  byte bVar1;
  int iVar2;
  float *pfVar3;
  
  if (DAT_0052863c == 0) {
    (*DAT_005ccda4)(param_1,2);
    return;
  }
  iVar2 = 0;
  pfVar3 = param_1;
  do {
    bVar1 = *pfVar3 < DAT_00528638;
    if (DAT_00528630 < *pfVar3) {
      bVar1 = bVar1 | 2;
    }
    if (pfVar3[1] < DAT_00528634) {
      bVar1 = bVar1 | 4;
    }
    if (DAT_005265e8 < pfVar3[1]) {
      bVar1 = bVar1 | 8;
    }
    (&DAT_005285f0)[iVar2] = bVar1;
    iVar2 = iVar2 + 1;
    pfVar3 = pfVar3 + 8;
  } while (iVar2 < 2);
  if ((DAT_005285f0 & DAT_005285f1) == 0) {
    if ((DAT_005285f0 == 0) && (DAT_005285f1 == 0)) {
      (*DAT_005ccda4)(param_1,2);
      return;
    }
    FUN_0043a850(param_1,&DAT_005285f0,0,1);
  }
  return;
}

