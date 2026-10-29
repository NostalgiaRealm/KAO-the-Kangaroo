// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00410c50

void FUN_00410c50(void)

{
  uint uVar1;
  uint *puVar2;
  float *pfVar3;
  int iVar4;
  float *pfVar5;
  int iVar6;
  int iVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  ushort *puVar10;
  int iVar11;
  int iStack00000004;
  undefined1 *puStack00000008;
  int iStack0000000c;
  ushort *puStack00000010;
  int in_stack_00001068;
  int in_stack_0000106c;
  int in_stack_00001070;
  
  FUN_004b3b20();
  iVar6 = 0;
  iStack00000004 = 0;
  if (0 < *(int *)(in_stack_00001068 + 0x3c)) {
    iVar11 = 0;
    do {
      puVar2 = (uint *)(*(int *)(in_stack_00001068 + 0x40) + iVar11);
      uVar1 = *puVar2;
      puVar8 = (undefined4 *)puVar2[0xb];
      puVar9 = (undefined4 *)(iVar6 * 0x10 + *(int *)(in_stack_00001068 + 0x10));
      for (iVar4 = (uVar1 & 0xfffffff) << 2; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar9 = *puVar8;
        puVar8 = puVar8 + 1;
        puVar9 = puVar9 + 1;
      }
      iVar6 = iVar6 + uVar1;
      iStack00000004 = iStack00000004 + 1;
      for (iVar4 = 0; iVar4 != 0; iVar4 = iVar4 + -1) {
        *(undefined1 *)puVar9 = *(undefined1 *)puVar8;
        puVar8 = (undefined4 *)((int)puVar8 + 1);
        puVar9 = (undefined4 *)((int)puVar9 + 1);
      }
      iVar11 = iVar11 + 0x60;
    } while (iStack00000004 < *(int *)(in_stack_00001068 + 0x3c));
  }
  iVar6 = *(int *)(in_stack_00001068 + 0x10);
  iVar4 = in_stack_00001070 +
          *(int *)(*(int *)(in_stack_00001068 + 0x38) + 0x24 + in_stack_0000106c * 0x28);
  iVar11 = *(int *)(in_stack_00001068 + 0x3c);
  if (*(int *)(in_stack_00001068 + 0x44) == 0) {
    iVar7 = 0;
    iStack00000004 = 0;
    puVar2 = (uint *)(*(int *)(in_stack_00001068 + 0x48) + iVar11 * iVar4 * 0xc);
    if (0 < iVar11) {
      puStack00000008 = &stack0x00000064;
      do {
        iVar11 = *(int *)(*(int *)(in_stack_00001068 + 0x40) + iVar7);
        if (0 < iVar11) {
          thunk_FUN_00410820(&stack0x00000014,puVar2);
          thunk_FUN_004980a0(&stack0x00000024,&stack0x00000014);
          if ((puVar2[1] & 0x2000) != 0) {
            pfVar5 = (float *)&stack0x00000024;
            iStack0000000c = 3;
            do {
              iVar4 = 3;
              pfVar3 = pfVar5;
              do {
                *pfVar3 = -*pfVar3;
                pfVar3 = pfVar3 + 1;
                iVar4 = iVar4 + -1;
              } while (iVar4 != 0);
              pfVar5 = pfVar5 + 4;
              iStack0000000c = iStack0000000c + -1;
            } while (iStack0000000c != 0);
          }
          thunk_FUN_0042cef0(&stack0x00000024,puVar2);
          thunk_FUN_00494e60(iVar6,(((puVar2[2] >> 10 & 7) << 3 | puVar2[1] >> 10 & 7) << 3 |
                                   *puVar2 >> 10 & 7) * iVar11 * 0x10 +
                                   *(int *)(*(int *)(in_stack_00001068 + 0x40) + 0x2c + iVar7),
                             &stack0x00000024,iVar11);
          thunk_FUN_0042cb20(puStack00000008,&stack0x00000024);
          iVar6 = iVar6 + iVar11 * 0x10;
        }
        puVar2 = puVar2 + 3;
        iStack00000004 = iStack00000004 + 1;
        iVar7 = iVar7 + 0x60;
        puStack00000008 = puStack00000008 + 0x40;
      } while (iStack00000004 < *(int *)(in_stack_00001068 + 0x3c));
    }
  }
  else {
    iVar7 = 0;
    iStack00000004 = 0;
    puVar10 = (ushort *)(*(int *)(in_stack_00001068 + 0x44) + iVar11 * iVar4 * 0x14);
    if (0 < iVar11) {
      puStack00000010 = puVar10 + 4;
      puStack00000008 = &stack0x00000064;
      do {
        iVar11 = *(int *)(*(int *)(in_stack_00001068 + 0x40) + iVar7);
        if (0 < iVar11) {
          thunk_FUN_00410590(&stack0x00000014,puVar10);
          thunk_FUN_004980a0(&stack0x00000024,&stack0x00000014);
          if ((*puVar10 & 0x8000) != 0) {
            pfVar5 = (float *)&stack0x00000024;
            iStack0000000c = 3;
            do {
              iVar4 = 3;
              pfVar3 = pfVar5;
              do {
                *pfVar3 = -*pfVar3;
                pfVar3 = pfVar3 + 1;
                iVar4 = iVar4 + -1;
              } while (iVar4 != 0);
              pfVar5 = pfVar5 + 4;
              iStack0000000c = iStack0000000c + -1;
            } while (iStack0000000c != 0);
          }
          thunk_FUN_0042cef0(&stack0x00000024,puStack00000010);
          thunk_FUN_00494e60(iVar6,(*puVar10 & 0x7fff) * iVar11 * 0x10 +
                                   *(int *)(*(int *)(in_stack_00001068 + 0x40) + 0x2c + iVar7),
                             &stack0x00000024,iVar11);
          thunk_FUN_0042cb20(puStack00000008,&stack0x00000024);
          iVar6 = iVar6 + iVar11 * 0x10;
        }
        puStack00000010 = puStack00000010 + 10;
        puVar10 = puVar10 + 10;
        iStack00000004 = iStack00000004 + 1;
        iVar7 = iVar7 + 0x60;
        puStack00000008 = puStack00000008 + 0x40;
      } while (iStack00000004 < *(int *)(in_stack_00001068 + 0x3c));
      thunk_FUN_00414fb0(in_stack_00001068);
      return;
    }
  }
  thunk_FUN_00414fb0(in_stack_00001068);
  return;
}


