/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040f578 FUN_0040f578
 * Signature and identifiers may be inferred. Body: 0040f578-0040f60d
 * Decompiler message: 
 */

void FUN_0040f578(undefined **param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined **ppuVar1;
  int iVar2;
  HMODULE pHVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined *puVar4;
  undefined4 uStack_11c;
  undefined1 *puStack_118;
  undefined1 *puStack_114;
  byte local_108 [256];
  undefined *local_8;
  
  puStack_114 = &stack0xfffffffc;
  local_8 = (undefined *)0x0;
  puStack_118 = &LAB_0040f60e;
  uStack_11c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_11c;
  if ((param_1 != &PTR_FUN_0040eb48) && (param_1 != *(undefined ***)(param_4 + -8))) {
    iVar2 = param_4;
    ppuVar1 = (undefined **)FUN_00402dcc((int)param_1);
    FUN_0040f578(ppuVar1,extraout_EDX,extraout_ECX,iVar2);
    FUN_00402d90((int)param_1,local_108);
    FUN_00403d0c((int *)&local_8,local_108);
    puVar4 = local_8;
    iVar2 = FUN_00404f0c(param_1);
    pHVar3 = (HMODULE)FUN_00404f14(iVar2);
    FUN_0040f3f0(puVar4,pHVar3,(undefined4 *)(param_4 + -4));
  }
  *in_FS_OFFSET = uStack_11c;
  puStack_114 = &LAB_0040f615;
  puStack_118 = (undefined1 *)0x40f60d;
  FUN_00403ae8((int *)&local_8);
  return;
}

