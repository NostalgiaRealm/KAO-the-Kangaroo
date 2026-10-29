/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0042dfc0 reviewed_ilt_target_0042dfc0
 * Signature and identifiers may be inferred. Body: 0042dfc0-0042e00c
 * Decompiler message: 
 */

undefined4 reviewed_ilt_target_0042dfc0(int param_1,float *param_2,float param_3)

{
  float *pfVar1;
  uint uVar2;
  uint uVar3;
  float *pfVar4;
  
  uVar3 = 0;
  pfVar4 = param_2;
  do {
    uVar2 = 0;
    pfVar1 = pfVar4;
    do {
      if (param_3 <= ABS(*(float *)((param_1 - (int)param_2) + (int)pfVar1) - *pfVar1)) {
        return 0;
      }
      uVar2 = uVar2 + 1;
      pfVar1 = pfVar1 + 1;
    } while (uVar2 < 3);
    uVar3 = uVar3 + 1;
    pfVar4 = pfVar4 + 4;
  } while (uVar3 < 4);
  return 1;
}

