/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00447dbc reviewed_launcher_00447dbc
 * Signature and identifiers may be inferred. Body: 00447dbc-00447e90
 * Decompiler message: 
 */

void reviewed_launcher_00447dbc(int *param_1,int param_2)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined *puVar4;
  int iVar5;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  uint *puStack_c;
  int *piStack_8;
  
  puStack_14 = &stack0xfffffffc;
  puStack_c = (uint *)0x0;
  puStack_18 = &LAB_00447e91;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  piStack_8 = param_1;
  (**(code **)(*param_1 + -0x10))(param_1,param_2);
  if (**(int **)(param_2 + 8) == 0xc) {
    iVar2 = FUN_0042c230(*(int *)(param_2 + 4));
    FUN_00403bd0((int *)&puStack_c,(undefined4 *)0x0,iVar2 + 1);
    uVar3 = FUN_00403d68((int)puStack_c);
    puVar4 = FUN_00403f2c((undefined *)puStack_c);
    FUN_0042c240(*(int *)(param_2 + 4),puVar4,uVar3);
    iVar2 = FUN_00403d68((int)puStack_c);
    if (0 < iVar2) {
      iVar5 = 1;
      do {
        cVar1 = *(char *)((int)puStack_c + iVar5 + -1);
        if ((cVar1 == '\n') || (cVar1 == '\r')) {
          FUN_0040409c((int *)&puStack_c,iVar5 - 1);
          break;
        }
        iVar5 = iVar5 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
    FUN_0042c2ec((int)piStack_8,puStack_c);
  }
  else if (**(int **)(param_2 + 8) == 0xb00b) {
    FUN_004441c0(piStack_8,
                 CONCAT31((int3)((uint)extraout_EDX >> 8),
                          *(undefined1 *)(*(int *)(param_2 + 4) + 0x47)),extraout_ECX);
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00447e98;
  puStack_18 = (undefined1 *)0x447e90;
  FUN_00403ae8((int *)&puStack_c);
  return;
}

