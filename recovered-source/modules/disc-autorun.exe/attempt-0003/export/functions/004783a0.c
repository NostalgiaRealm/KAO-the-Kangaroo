/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004783a0 FUN_004783a0
 * Signature and identifiers may be inferred. Body: 004783a0-00478703
 * Decompiler message: 
 */

void FUN_004783a0(int param_1)

{
  int *piVar1;
  char cVar2;
  int iVar3;
  undefined4 *puVar4;
  int unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 local_28;
  undefined1 local_24;
  undefined4 local_20;
  undefined1 local_1c;
  undefined4 local_18;
  undefined1 local_14;
  uint *local_10;
  int local_c;
  int local_8;
  
  puStack_38 = &stack0xfffffffc;
  local_10 = (uint *)0x0;
  local_8 = 0;
  puStack_3c = &LAB_00478704;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  if (*(int *)(param_1 + 0x3d8) != 0) {
    (**(code **)(**(int **)(*(int *)(param_1 + 0x2e8) + 0x1f0) + 0x40))();
    FUN_00425af4(*(int **)(param_1 + 0x2e8),0);
    if (-1 < DAT_0048e624) {
      local_c = DAT_0048e624 + 1;
      unaff_EDI = 0;
      uVar5 = true;
      puVar4 = &DAT_0047d930;
      do {
        FUN_0042c2bc(*(int *)(param_1 + 0x2e4),(int *)&local_10);
        FUN_00403e78(local_10,(uint *)*puVar4);
        if ((bool)uVar5) break;
        unaff_EDI = unaff_EDI + 1;
        puVar4 = (undefined4 *)((int)puVar4 + 0xfc6);
        local_c = local_c + -1;
        uVar5 = local_c == 0;
      } while (!(bool)uVar5);
    }
    iVar3 = *(int *)((int)&DAT_0047d93c + unaff_EDI * 0xfc6);
    if (-1 < iVar3 + -1) {
      puVar4 = &DAT_0047d930;
      local_c = iVar3;
      do {
        FUN_00403ae8(&local_8);
        *(undefined4 *)(param_1 + 0x3bc) = *(undefined4 *)((int)puVar4 + unaff_EDI * 0xfc6 + 0x12);
        *(undefined4 *)(param_1 + 0x3c0) = *(undefined4 *)((int)puVar4 + unaff_EDI * 0xfc6 + 0x16);
        *(undefined4 *)(param_1 + 0x3c4) = *(undefined4 *)((int)puVar4 + unaff_EDI * 0xfc6 + 0x1a);
        *(undefined4 *)(param_1 + 0x3cc) = *(undefined4 *)((int)puVar4 + unaff_EDI * 0xfc6 + 0x1e);
        *(undefined4 *)(param_1 + 0x3d0) = *(undefined4 *)((int)puVar4 + unaff_EDI * 0xfc6 + 0x22);
        cVar2 = (**(code **)(**(int **)(param_1 + 0x2fc) + 0xb4))();
        if (cVar2 != '\0') {
          cVar2 = (**(code **)(**(int **)(param_1 + 0x3b4) + 0xb4))();
          if (((cVar2 != '\0') && (*(int *)(param_1 + 0x3cc) == 1)) &&
             (*(int *)(param_1 + 0x3d0) == 1)) {
            local_28 = *(undefined4 *)(param_1 + 0x3bc);
            local_24 = 0;
            local_20 = *(undefined4 *)(param_1 + 0x3c0);
            local_1c = 0;
            local_18 = *(undefined4 *)(param_1 + 0x3c4);
            local_14 = 0;
            FUN_00408e40((byte *)"%5d x %-5d   %-4d bpp",&local_28,2,&local_8);
          }
        }
        cVar2 = (**(code **)(**(int **)(param_1 + 0x2fc) + 0xb4))();
        if (cVar2 != '\0') {
          cVar2 = (**(code **)(**(int **)(param_1 + 0x3b4) + 0xb4))();
          if ((cVar2 == '\0') && (*(int *)(param_1 + 0x3cc) == 1)) {
            local_28 = *(undefined4 *)(param_1 + 0x3bc);
            local_24 = 0;
            local_20 = *(undefined4 *)(param_1 + 0x3c0);
            local_1c = 0;
            local_18 = *(undefined4 *)(param_1 + 0x3c4);
            local_14 = 0;
            FUN_00408e40((byte *)"%5d x %-5d   %-4d bpp",&local_28,2,&local_8);
          }
        }
        cVar2 = (**(code **)(**(int **)(param_1 + 0x2fc) + 0xb4))();
        if (cVar2 == '\0') {
          cVar2 = (**(code **)(**(int **)(param_1 + 0x3b4) + 0xb4))();
          if (((cVar2 != '\0') && (*(int *)(param_1 + 0x3cc) == 0)) &&
             (*(int *)(param_1 + 0x3d0) == 1)) {
            local_28 = *(undefined4 *)(param_1 + 0x3bc);
            local_24 = 0;
            local_20 = *(undefined4 *)(param_1 + 0x3c0);
            local_1c = 0;
            local_18 = *(undefined4 *)(param_1 + 0x3c4);
            local_14 = 0;
            FUN_00408e40((byte *)"%5d x %-5d   %-4d bpp",&local_28,2,&local_8);
          }
        }
        cVar2 = (**(code **)(**(int **)(param_1 + 0x2fc) + 0xb4))();
        if (cVar2 == '\0') {
          cVar2 = (**(code **)(**(int **)(param_1 + 0x3b4) + 0xb4))();
          if ((cVar2 == '\0') && (*(int *)(param_1 + 0x3cc) == 0)) {
            local_28 = *(undefined4 *)(param_1 + 0x3bc);
            local_24 = 0;
            local_20 = *(undefined4 *)(param_1 + 0x3c0);
            local_1c = 0;
            local_18 = *(undefined4 *)(param_1 + 0x3c4);
            local_14 = 0;
            FUN_00408e40((byte *)"%5d x %-5d   %-4d bpp",&local_28,2,&local_8);
          }
        }
        if (local_8 != 0) {
          piVar1 = *(int **)(*(int *)(param_1 + 0x2e8) + 0x1f0);
          (**(code **)(*piVar1 + 0x34))(piVar1,local_8);
          if ((*(int *)(param_1 + 0x3bc) == 0x200) && (*(int *)(param_1 + 0x3c0) == 0x180)) {
            iVar3 = FUN_00425ad8(*(int **)(param_1 + 0x2e8));
            if (iVar3 == 0) {
              iVar3 = (**(code **)(**(int **)(*(int *)(param_1 + 0x2e8) + 0x1f0) + 0x14))();
              FUN_00425af4(*(int **)(param_1 + 0x2e8),iVar3 - 1);
            }
          }
          if ((*(int *)(param_1 + 0x3bc) == 0x280) && (*(int *)(param_1 + 0x3c0) == 0x1e0)) {
            iVar3 = (**(code **)(**(int **)(*(int *)(param_1 + 0x2e8) + 0x1f0) + 0x14))();
            FUN_00425af4(*(int **)(param_1 + 0x2e8),iVar3 - 1);
          }
        }
        puVar4 = puVar4 + 5;
        local_c = local_c + -1;
      } while (local_c != 0);
    }
  }
  *in_FS_OFFSET = uStack_40;
  puStack_38 = &LAB_0047870b;
  puStack_3c = (undefined1 *)0x4786fb;
  FUN_00403ae8((int *)&local_10);
  puStack_3c = (undefined1 *)0x478703;
  FUN_00403ae8(&local_8);
  return;
}

