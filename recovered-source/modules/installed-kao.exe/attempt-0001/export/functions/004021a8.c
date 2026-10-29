/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004021a8 thunk_FUN_004953b0
 * Signature and identifiers may be inferred. Body: 004021a8-004021ac
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004953b0(int param_1,int param_2)

{
  byte bVar1;
  float *pfVar2;
  
  if (param_2 != 0) {
    pfVar2 = (float *)(param_1 + 0x10);
    do {
      if (_DAT_004de82c <= pfVar2[-2]) {
        bVar1 = 0;
        if (DAT_004de7e8 < pfVar2[-2]) {
          bVar1 = 0x20;
        }
        if (_DAT_005b45b0 <= *pfVar2) {
          if (_DAT_005b45b8 < *pfVar2) {
            bVar1 = bVar1 | 2;
          }
        }
        else {
          bVar1 = bVar1 | 1;
        }
        if (_DAT_005b45b4 <= pfVar2[1]) {
          if (_DAT_005b45bc < pfVar2[1]) {
            bVar1 = bVar1 | 8;
          }
        }
        else {
          bVar1 = bVar1 | 4;
        }
        pfVar2[2] = (float)(uint)bVar1;
      }
      pfVar2 = pfVar2 + 8;
      param_2 = param_2 + -1;
    } while (param_2 != 0);
  }
  return;
}

