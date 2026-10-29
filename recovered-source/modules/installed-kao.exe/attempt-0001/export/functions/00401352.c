/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401352 thunk_FUN_00447f80
 * Signature and identifiers may be inferred. Body: 00401352-00401356
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00447f80(int param_1,int param_2,int param_3,int param_4)

{
  ulonglong uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  
  iVar2 = thunk_FUN_004a4c90();
  uVar4 = DAT_00557724 + param_2;
  DAT_0055772c = DAT_0055772c + 1;
  uVar3 = DAT_00557738 + param_3;
  DAT_00557734 = DAT_00557734 + 1;
  DAT_0055771c = DAT_0055771c + param_2;
  DAT_00557730 = DAT_00557730 + param_3;
  DAT_00557724 = uVar4;
  DAT_00557738 = uVar3;
  if (0x7d < iVar2 - DAT_00557728) {
    _DAT_00557744 = (float)(iVar2 - DAT_00557728);
    uVar1 = (ulonglong)DAT_0055772c;
    DAT_0055772c = 0;
    DAT_00557724 = 0;
    DAT_00557738 = 0;
    _DAT_0055773c = ((float)uVar1 * 125.0) / _DAT_00557744;
    _DAT_0055774c = ((float)uVar3 * 125.0) / _DAT_00557744;
    _DAT_00557744 = ((float)uVar4 * 125.0) / _DAT_00557744;
    DAT_00557728 = iVar2;
  }
  if (iVar2 - DAT_00557720 != 0) {
    _DAT_00557748 = (float)(iVar2 - DAT_00557720);
    _DAT_00557740 = ((float)DAT_00557734 * 125.0) / _DAT_00557748;
    _DAT_00557750 = ((float)DAT_00557730 * 125.0) / _DAT_00557748;
    _DAT_00557748 = ((float)DAT_0055771c * 125.0) / _DAT_00557748;
  }
  if (param_1 != 0) {
    if (param_4 != 0) {
      (*DAT_005ccd8c)(0,0,s_fps__6_2f__avg___6_2f_004d2c6c,(double)_DAT_0055773c,
                      (double)_DAT_00557740);
      return;
    }
    (*DAT_005ccd8c)(0,0,s_fps__6_2f___i___i___i___i_004d2c4c,(double)_DAT_0055773c,DAT_00632ca0,
                    DAT_00632ca4,DAT_00632ca8,DAT_00632cac);
    (*DAT_005ccd8c)(0,0x14,s_tps__6_2f__avg___6_2f_004d2c30,(double)_DAT_00557744,
                    (double)_DAT_00557748);
  }
  return;
}

