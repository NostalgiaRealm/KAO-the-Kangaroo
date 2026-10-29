/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00466350 FUN_00466350
 * Signature and identifiers may be inferred. Body: 00466350-004663e7
 * Decompiler message: 
 */

void FUN_00466350(int *param_1,int param_2,int *param_3,int param_4,int param_5)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  piVar1 = param_1 + param_2 + 0x10;
  if (param_1[4] != 100) {
    iVar2 = *param_1;
    *(undefined4 *)(iVar2 + 0x14) = 0x12;
    *(int *)(iVar2 + 0x18) = param_1[4];
    (**(code **)*param_1)();
  }
  if (*piVar1 == 0) {
    iVar2 = FUN_0046620c((int)param_1);
    *piVar1 = iVar2;
  }
  iVar2 = 0;
  do {
    iVar3 = (*param_3 * param_5 + 0x32) / 100;
    if (iVar3 < 1) {
      iVar3 = 1;
    }
    if (0x7fff < iVar3) {
      iVar3 = 0x7fff;
    }
    if ((param_4 != 0) && (0xff < iVar3)) {
      iVar3 = 0xff;
    }
    param_3 = param_3 + 1;
    *(short *)(*piVar1 + iVar2 * 2) = (short)iVar3;
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x40);
  *(undefined4 *)(*piVar1 + 0x80) = 0;
  return;
}

