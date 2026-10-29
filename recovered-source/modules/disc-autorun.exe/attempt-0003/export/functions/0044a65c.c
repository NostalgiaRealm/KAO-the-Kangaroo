/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044a65c FUN_0044a65c
 * Signature and identifiers may be inferred. Body: 0044a65c-0044a716
 * Decompiler message: 
 */

void FUN_0044a65c(int param_1,int param_2)

{
  char *pcVar1;
  LPCSTR pCVar2;
  LPCSTR pCVar3;
  UINT *in_FS_OFFSET;
  undefined1 uVar4;
  undefined1 uVar5;
  UINT UVar6;
  UINT UStack_120;
  undefined1 *puStack_11c;
  undefined1 *puStack_118;
  undefined *local_10c;
  byte local_108 [256];
  undefined *local_8;
  
  puStack_118 = &stack0xfffffffc;
  local_10c = (undefined *)0x0;
  local_8 = (undefined *)0x0;
  puStack_11c = &LAB_0044a717;
  UStack_120 = *in_FS_OFFSET;
  *in_FS_OFFSET = (UINT)&UStack_120;
  FUN_00403b80((int *)&local_8,*(int *)(param_2 + 4));
  uVar4 = 0;
  uVar5 = local_8 == (undefined *)0x0;
  if (!(bool)uVar5) {
    pcVar1 = FUN_00408504(local_8);
    FUN_00402c38((char *)local_108,pcVar1);
    FUN_004029c8(local_108,&DAT_0044a724);
    if (!(bool)uVar4 && !(bool)uVar5) {
      FUN_00403d70((int *)&local_8,(undefined4 *)&DAT_0044a730);
    }
  }
  UVar6 = 0x10;
  FUN_00449ed0(param_1,(int *)&local_10c);
  pCVar2 = FUN_00403f2c(local_10c);
  pCVar3 = FUN_00403f2c(local_8);
  FUN_0044a504(param_1,pCVar3,pCVar2,UVar6);
  *in_FS_OFFSET = UVar6;
  puStack_11c = &LAB_0044a71e;
  UStack_120 = 0x44a70e;
  FUN_00403ae8((int *)&local_10c);
  UStack_120 = 0x44a716;
  FUN_00403ae8((int *)&local_8);
  return;
}

