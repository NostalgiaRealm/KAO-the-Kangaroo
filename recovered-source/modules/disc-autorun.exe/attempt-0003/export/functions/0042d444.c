/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042d444 FUN_0042d444
 * Signature and identifiers may be inferred. Body: 0042d444-0042d4c4
 * Decompiler message: 
 */

void FUN_0042d444(int param_1,int *param_2)

{
  char *pcVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = *param_2;
  if (iVar2 == 0xc) {
    uVar3 = FUN_0040892c((char *)param_2[2]);
    FUN_00408958(*(int *)(param_1 + 0x54));
    *(undefined4 *)(param_1 + 0x54) = uVar3;
    FUN_0042bebc(param_1,*param_2,param_2[1],param_2[2]);
  }
  else if (iVar2 == 0xd) {
    pcVar1 = *(char **)(param_1 + 0x54);
    if (pcVar1 == (char *)0x0) {
      pcVar1 = "";
    }
    pcVar1 = FUN_00408754((char *)param_2[2],pcVar1,param_2[1] + -1);
    iVar2 = FUN_004086c4(pcVar1);
    param_2[3] = iVar2;
  }
  else if (iVar2 == 0xe) {
    if (*(char **)(param_1 + 0x54) == (char *)0x0) {
      param_2[3] = 0;
    }
    else {
      iVar2 = FUN_004086c4(*(char **)(param_1 + 0x54));
      param_2[3] = iVar2;
    }
  }
  return;
}

