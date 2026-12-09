/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046d0c8 reviewed_launcher_0046d0c8
 * Signature and identifiers may be inferred. Body: 0046d0c8-0046d209
 * Decompiler message: 
 */

void reviewed_launcher_0046d0c8(int *param_1,char param_2)

{
  int *piVar1;
  int iVar2;
  byte extraout_DL;
  int iVar3;
  
  piVar1 = FUN_004031a4(param_1,param_2);
  FUN_00402e44((int *)piVar1[0x50]);
  FUN_00402e44((int *)piVar1[0x51]);
  FUN_00402e44((int *)piVar1[0x52]);
  FUN_00402e44((int *)piVar1[0x53]);
  FUN_00402e44((int *)piVar1[0x54]);
  FUN_00402e44((int *)piVar1[0x55]);
  iVar2 = FUN_00404cb8(piVar1[0x5c]);
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    do {
      FUN_00402e44(*(int **)(piVar1[0x5c] + 4 + iVar3 * 0x30));
      FUN_00402e44(*(int **)(piVar1[0x5c] + 8 + iVar3 * 0x30));
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  iVar2 = FUN_00404cb8(piVar1[0x5b]);
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    do {
      FUN_00402e44(*(int **)(piVar1[0x5b] + 0xc + iVar3 * 0x24));
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  FUN_00404e74(piVar1 + 0x5a,(int)&DAT_0046cc44,1);
  FUN_00404e74(piVar1 + 0x5b,(int)&DAT_0046cc68,1);
  FUN_00404e74(piVar1 + 0x5c,(int)&DAT_0046cc8c,1);
  FUN_00402e44((int *)piVar1[0x6a]);
  FUN_00402e44((int *)piVar1[0x6b]);
  FUN_0044c810(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar1);
  }
  return;
}

