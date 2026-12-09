/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040130c thunk_FUN_0042cb50
 * Signature and identifiers may be inferred. Body: 0040130c-00401310
 * Decompiler message: 
 */

void thunk_FUN_0042cb50(float *param_1,int param_2)

{
  float *pfVar1;
  int iVar2;
  int iVar3;
  float *pfVar4;
  
  iVar3 = 4;
  pfVar4 = param_1;
  do {
    iVar2 = 3;
    pfVar1 = pfVar4;
    do {
      *pfVar1 = -*(float *)((param_2 - (int)param_1) + (int)pfVar1);
      pfVar1 = pfVar1 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
    pfVar4 = pfVar4 + 4;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  return;
}

