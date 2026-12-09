/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044b42c FUN_0044b42c
 * Signature and identifiers may be inferred. Body: 0044b42c-0044b4ba
 * Decompiler message: 
 */

char FUN_0044b42c(int param_1,undefined4 param_2,int *param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 extraout_EDX;
  
  iVar3 = *(int *)(DAT_0047d7d4 + 0x60);
  if (iVar3 == 0) {
LAB_0044b457:
    iVar2 = *(int *)(param_1 + 0x38);
    if ((iVar3 != iVar2) && (iVar2 != 0)) {
      iVar3 = FUN_0042d260(iVar2,param_2,0,param_3);
      if (iVar3 == 1) goto LAB_0044b477;
    }
    cVar1 = '\0';
  }
  else {
    iVar2 = FUN_0042d260(iVar3,param_2,0,param_3);
    if (iVar2 != 1) goto LAB_0044b457;
LAB_0044b477:
    cVar1 = '\x01';
  }
  if (cVar1 == '\0') {
    uVar4 = FUN_00402fbc(param_3,(int)&PTR_reviewed_launcher_0043756c_00436db4);
    if ((((char)uVar4 != '\0') && (*(char *)((int)param_3 + 0x59) != '\0')) &&
       ((char)param_3[0x14] != '\0')) {
      FUN_004376a8(param_3,CONCAT31((int3)((uint)extraout_EDX >> 8),
                                    *(short *)((int)param_3 + 0x32) != 0));
    }
  }
  return cVar1;
}

