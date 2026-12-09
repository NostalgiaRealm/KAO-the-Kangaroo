/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004010aa thunk_FUN_0049df90
 * Signature and identifiers may be inferred. Body: 004010aa-004010ae
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0049df90(int param_1,float param_2,int param_3)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  float10 fVar4;
  float10 fVar5;
  undefined4 unaff_retaddr;
  
  if ((DAT_005e3564 == 0) && (((float)(&DAT_005ccfa4)[param_1 * 9] != param_2 || (param_3 != 0)))) {
    piVar1 = (int *)(&DAT_005ccf98)[param_1 * 9];
    iVar3 = *piVar1;
    fVar4 = (float10)log2((float10)1.0 - (float10)_DAT_004df0d4 * (float10)param_2);
    fVar5 = (float10)1.4426950408889634 * (float10)0.6931471805599453 * fVar4 * (float10)2.5;
    fVar4 = ROUND(fVar5);
    fVar5 = (float10)f2xm1(fVar5 - fVar4);
    fscale((float10)1 + fVar5,fVar4);
    uVar2 = __ftol();
    iVar3 = (**(code **)(iVar3 + 0x3c))(piVar1,uVar2);
    if (iVar3 != 0) {
      thunk_FUN_0042ec60(s_Cant_Set_Volume___004df288);
    }
    (&DAT_005ccfa4)[param_1 * 9] = unaff_retaddr;
  }
  return;
}

