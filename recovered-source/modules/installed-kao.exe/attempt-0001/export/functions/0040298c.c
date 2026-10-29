/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040298c thunk_FUN_004070e0
 * Signature and identifiers may be inferred. Body: 0040298c-00402990
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004070e0(float param_1)

{
  undefined4 uVar1;
  float10 fVar2;
  float10 fVar3;
  
  if (DAT_005ccf78 != 0) {
    fVar2 = (float10)log2((float10)1.0 - (float10)param_1);
    fVar3 = (float10)1.4426950408889634 * (float10)0.6931471805599453 * fVar2 * (float10)2.5;
    fVar2 = ROUND(fVar3);
    fVar3 = (float10)f2xm1(fVar3 - fVar2);
    fVar2 = (float10)fscale((float10)1 + fVar3,fVar2);
    _DAT_0050bdd0 = (float)(fVar2 * (float10)-10000.0);
    uVar1 = __ftol();
    (**(code **)(*DAT_0050bdc8 + 0x3c))(DAT_0050bdc8,uVar1);
    if (DAT_005ccf7c == 2) {
      (**(code **)(*DAT_004e4c94 + 0x3c))(DAT_004e4c94,uVar1);
    }
  }
  return;
}

