// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004013ca

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __fastcall thunk_FUN_004264b0(undefined4 param_1)

{
  int iVar1;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined2 extraout_var_02;
  undefined2 uVar2;
  bool bVar3;
  
  uVar2 = (undefined2)((uint)param_1 >> 0x10);
  if (DAT_0055b068 != 0) {
    DAT_00524934 = 0;
    return;
  }
  if (((byte)DAT_00557d3c & 3) == 0) {
    DAT_0052482c = thunk_FUN_004a5600(6);
    DAT_005248e4 = thunk_FUN_004a5600(2);
    DAT_005248e8 = thunk_FUN_004a5600(3);
    DAT_005248f0 = thunk_FUN_004a5600(0);
    DAT_00524840 = thunk_FUN_004a5600(1);
    uVar2 = extraout_var;
    if ((DAT_0052486c != 0) &&
       ((iVar1 = thunk_FUN_004a5600(0xd), uVar2 = extraout_var_00, iVar1 != 0 || (DAT_00524938 != 0)
        ))) {
      DAT_005248cc = DAT_00578d28 + _DAT_004c70e0;
      DAT_0052493c = 0x7d;
      DAT_00524898 = 0x42c80000;
      DAT_00524938 = 0;
    }
  }
  if ((DAT_0052482c == 0) || (iVar1 = thunk_FUN_0045e000(), uVar2 = extraout_var_01, iVar1 == 0)) {
    if (DAT_00524930 != 0) {
      DAT_00524930 = DAT_00524930 - 1;
    }
  }
  else {
    if (DAT_00524930 == 0) {
      DAT_005248cc = DAT_00578d28 + _DAT_004c70e0;
      DAT_0052493c = 0x7d;
      DAT_00524898 = 0x42c80000;
    }
    bVar3 = DAT_00524930 == DAT_004cf688;
    if (DAT_004cf688 <= DAT_00524930) goto LAB_004265ba;
    DAT_00524930 = DAT_00524930 + 1;
  }
  bVar3 = DAT_00524930 == DAT_004cf688;
LAB_004265ba:
  if (!bVar3) {
    DAT_00524934 = 0;
    return;
  }
  if (DAT_005248e4 != 0) {
    thunk_FUN_0046d5e0(DAT_00578d1c._2_2_ + -0x80);
    uVar2 = extraout_var_02;
  }
  if (DAT_005248e8 != 0) {
    thunk_FUN_0046d5e0(CONCAT22(uVar2,DAT_00578d1c._2_2_ + 0x80));
  }
  if ((DAT_005248f0 != 0) && (DAT_00524934 = DAT_00524934 + -0x80, DAT_00524934 < -0x2000)) {
    DAT_00524934 = -0x2000;
  }
  if (DAT_00524840 != 0) {
    if (0x2000 < (short)(DAT_00524934 + 0x80)) {
      DAT_00524934 = 0x2000;
      return;
    }
    DAT_00524934 = DAT_00524934 + 0x80;
    return;
  }
  return;
}


