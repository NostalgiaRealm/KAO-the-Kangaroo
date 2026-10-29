/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00479630 FUN_00479630
 * Signature and identifiers may be inferred. Body: 00479630-004796cb
 * Decompiler message: 
 */

void FUN_00479630(int param_1)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar1 = FUN_0042f2fc(*(int *)(param_1 + 0x2e0));
  if (-1 < iVar1 + -1) {
    iVar6 = 0;
    do {
      piVar2 = (int *)FUN_0042f2c0(*(int *)(param_1 + 0x2e0),iVar6);
      uVar3 = FUN_00402fbc(piVar2,(int)&LAB_00420d3c);
      if ((char)uVar3 != '\0') {
        piVar2 = (int *)FUN_0042f2c0(*(int *)(param_1 + 0x2e0),iVar6);
        iVar4 = FUN_00402fd4(piVar2,(int)&LAB_00420d3c);
        iVar4 = *(int *)(iVar4 + 0xc);
        piVar2 = (int *)FUN_0042f2c0(*(int *)(param_1 + 0x2e0),iVar6);
        iVar5 = FUN_00402fd4(piVar2,(int)&LAB_00420d3c);
        FUN_0042c2ec(iVar5,*(uint **)(&DAT_0047d8f0 + iVar4 * 4));
        piVar2 = (int *)FUN_0042f2c0(*(int *)(param_1 + 0x2e0),iVar6);
        piVar2 = (int *)FUN_00402fd4(piVar2,(int)&LAB_00420d3c);
        (**(code **)(*piVar2 + 0x78))();
      }
      iVar6 = iVar6 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return;
}

