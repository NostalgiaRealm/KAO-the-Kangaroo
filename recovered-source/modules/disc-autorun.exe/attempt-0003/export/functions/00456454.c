/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00456454 reviewed_launcher_00456454
 * Signature and identifiers may be inferred. Body: 00456454-00456514
 * Decompiler message: 
 */

void reviewed_launcher_00456454(int *param_1,int param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined *puStack_20;
  undefined1 *puStack_1c;
  int iStack_c;
  uint *puStack_8;
  
  puStack_1c = &stack0xfffffffc;
  puStack_8 = (uint *)0x0;
  puStack_20 = &UNK_00456515;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  iVar2 = FUN_00455f20((int)param_1,*(int *)(param_2 + 4));
  if (iVar2 != 0) {
    if (**(int **)(param_2 + 8) == 0xc) {
      FUN_00403ca0((int *)&puStack_8,*(char **)(*(int *)(param_2 + 8) + 8));
      iStack_c = FUN_00403d68((int)puStack_8);
      if (0 < iStack_c) {
        iVar3 = 1;
        do {
          cVar1 = *(char *)((int)puStack_8 + iVar3 + -1);
          if ((cVar1 == '\n') || (cVar1 == '\r')) {
            FUN_0040409c((int *)&puStack_8,iVar3 - 1);
            break;
          }
          iVar3 = iVar3 + 1;
          iStack_c = iStack_c + -1;
        } while (iStack_c != 0);
      }
      FUN_0042c2ec(iVar2,puStack_8);
    }
    else if (**(int **)(param_2 + 8) == 0xb00b) {
      func_0x0045594c(iVar2,*(undefined4 *)(*(int *)(param_2 + 8) + 4));
    }
  }
  (**(code **)(*param_1 + -0x10))(param_1,param_2);
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &UNK_0045651c;
  puStack_20 = (undefined *)0x456514;
  FUN_00403ae8((int *)&puStack_8);
  return;
}

