/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00447b24 FUN_00447b24
 * Signature and identifiers may be inferred. Body: 00447b24-00447bfc
 * Decompiler message: 
 */

void FUN_00447b24(int *param_1,int *param_2,undefined4 param_3)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined *puVar4;
  int iVar5;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  uint *local_10;
  undefined4 local_c;
  int *local_8;
  
  puStack_1c = &stack0xfffffffc;
  local_10 = (uint *)0x0;
  puStack_20 = &LAB_00447bfd;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_c = param_3;
  local_8 = param_2;
  iVar2 = FUN_00430c8c((int)param_1);
  if (iVar2 == 1) {
    iVar2 = FUN_0042c230((int)local_8);
    FUN_00403bd0((int *)&local_10,(undefined4 *)0x0,iVar2 + 1);
    uVar3 = FUN_00403d68((int)local_10);
    puVar4 = FUN_00403f2c((undefined *)local_10);
    FUN_0042c240((int)local_8,puVar4,uVar3);
    iVar2 = FUN_00403d68((int)local_10);
    if (0 < iVar2) {
      iVar5 = 1;
      do {
        cVar1 = *(char *)((int)local_10 + iVar5 + -1);
        if ((cVar1 == '\n') || (cVar1 == '\r')) {
          FUN_0040409c((int *)&local_10,iVar5 - 1);
          break;
        }
        iVar5 = iVar5 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
    FUN_0042c2ec((int)param_1,local_10);
  }
  FUN_00430b00(param_1,local_8);
  FUN_0042b8d4(local_8,CONCAT31((int3)((uint)extraout_EDX >> 8),5),extraout_ECX);
  if ((*(byte *)(param_1 + 8) & 1) == 0) {
    FUN_004441c0(param_1,CONCAT31((int3)((uint)extraout_EDX_00 >> 8),1),extraout_ECX_00);
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_00447c04;
  puStack_20 = (undefined1 *)0x447bfc;
  FUN_00403ae8((int *)&local_10);
  return;
}

