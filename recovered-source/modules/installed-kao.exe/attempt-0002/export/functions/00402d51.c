/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402d51 thunk_FUN_00499fd0
 * Signature and identifiers may be inferred. Body: 00402d51-00402d55
 * Decompiler message: 
 */

void thunk_FUN_00499fd0(int *param_1,int param_2,int *param_3,int *param_4,int param_5)

{
  uint *puVar1;
  undefined1 uVar2;
  int iVar3;
  undefined1 *puVar4;
  uint uVar5;
  uint *puVar6;
  int iVar7;
  int iVar8;
  uint *puVar9;
  int iVar10;
  uint *puStack_8;
  
  if ((((0x20 < *param_3) && (0x20 < *param_4)) && (DAT_004d3460 != 0)) && (param_5 != 1)) {
    iVar7 = *param_3 / 2;
    iVar10 = *param_4 / 2;
    if (param_2 == 0) {
      puStack_8 = (uint *)thunk_FUN_0049a380(iVar10 * iVar7 * 4,0x38,
                                             s_C__Tate_Tatuator_denis_asrc_resi_004deb2c);
      puVar6 = (uint *)*param_1;
      puVar9 = puStack_8;
      for (iVar8 = iVar10; iVar3 = iVar7, iVar8 != 0; iVar8 = iVar8 + -1) {
        for (; iVar3 != 0; iVar3 = iVar3 + -1) {
          puVar1 = puVar6 + *param_3;
          if (DAT_004d3460 == 1) {
            uVar5 = (int)((uint)(byte)puVar1[1] + (uint)(byte)puVar6[1] + (uint)(byte)*puVar6 +
                         (uint)(byte)*puVar1) >> 2 & 0xffU |
                    ((uint)CONCAT11((char)((int)((uint)*(byte *)((int)puVar1 + 7) +
                                                 (uint)*(byte *)((int)puVar1 + 3) +
                                                 (uint)*(byte *)((int)puVar6 + 7) +
                                                (uint)*(byte *)((int)puVar6 + 3)) >> 2),
                                    (char)((int)((uint)*(byte *)((int)puVar1 + 6) +
                                                 (uint)*(byte *)((int)puVar1 + 2) +
                                                 (uint)*(byte *)((int)puVar6 + 6) +
                                                (uint)*(byte *)((int)puVar6 + 2)) >> 2)) << 8 |
                    (int)((uint)*(byte *)((int)puVar1 + 5) + (uint)*(byte *)((int)puVar1 + 1) +
                          (uint)*(byte *)((int)puVar6 + 5) + (uint)*(byte *)((int)puVar6 + 1)) >> 2
                    & 0xffU) << 8;
          }
          else {
            uVar5 = *puVar6;
          }
          *puVar9 = uVar5;
          puVar9 = puVar9 + 1;
          puVar6 = puVar6 + 2;
        }
        puVar6 = puVar6 + *param_3;
      }
    }
    else {
      puStack_8 = (uint *)thunk_FUN_0049a380(iVar10 * iVar7,0x2a,
                                             s_C__Tate_Tatuator_denis_asrc_resi_004deb2c);
      puVar4 = (undefined1 *)*param_1;
      puVar6 = puStack_8;
      for (iVar8 = iVar10; iVar3 = iVar7, iVar8 != 0; iVar8 = iVar8 + -1) {
        for (; iVar3 != 0; iVar3 = iVar3 + -1) {
          uVar2 = *puVar4;
          puVar4 = puVar4 + 2;
          *(undefined1 *)puVar6 = uVar2;
          puVar6 = (uint *)((int)puVar6 + 1);
        }
        puVar4 = puVar4 + *param_3;
      }
    }
    *param_3 = iVar7;
    *param_4 = iVar10;
    thunk_FUN_0049a740(*param_1,0x46,s_C__Tate_Tatuator_denis_asrc_resi_004deb2c);
    *param_1 = (int)puStack_8;
  }
  return;
}

