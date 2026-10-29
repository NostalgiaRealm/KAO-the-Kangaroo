/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401c17 thunk_FUN_0049cb60
 * Signature and identifiers may be inferred. Body: 00401c17-00401c1b
 * Decompiler message: 
 */

void thunk_FUN_0049cb60(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  uint uVar5;
  undefined4 *puVar6;
  uint unaff_EDI;
  undefined4 *puVar7;
  undefined4 uStack_28;
  undefined4 *puStack_24;
  undefined4 *puStack_20;
  undefined4 *puStack_1c;
  undefined4 *puStack_18;
  undefined4 *puStack_14;
  undefined4 uStack_4;
  
  uVar3 = param_4;
  uVar2 = param_2;
  piVar1 = param_1;
  if (DAT_005e3564 == 0) {
    puStack_18 = &param_4;
    puStack_14 = (undefined4 *)0x0;
    puStack_1c = &param_2;
    puStack_20 = &param_1;
    puStack_24 = &uStack_4;
    uStack_28 = param_4;
    iVar4 = (**(code **)(*param_1 + 0x2c))(param_1,param_2);
    if (iVar4 == -0x7787ff6a) {
      (**(code **)(*piVar1 + 0x50))(piVar1);
      iVar4 = (**(code **)(*piVar1 + 0x2c))
                        (piVar1,uVar2,uVar3,&uStack_28,&puStack_20,&puStack_1c,&puStack_14,0);
    }
    if (iVar4 == 0) {
      puVar6 = puStack_14;
      puVar7 = puStack_24;
      for (uVar5 = (uint)puStack_1c >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
        *puVar7 = *puVar6;
        puVar6 = puVar6 + 1;
        puVar7 = puVar7 + 1;
      }
      for (uVar5 = (uint)puStack_1c & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
        *(undefined1 *)puVar7 = *(undefined1 *)puVar6;
        puVar6 = (undefined4 *)((int)puVar6 + 1);
        puVar7 = (undefined4 *)((int)puVar7 + 1);
      }
      if (puStack_18 != (undefined4 *)0x0) {
        puVar6 = (undefined4 *)((int)puStack_1c + (int)puStack_14);
        puVar7 = puStack_18;
        for (uVar5 = unaff_EDI >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
          *puVar7 = *puVar6;
          puVar6 = puVar6 + 1;
          puVar7 = puVar7 + 1;
        }
        for (uVar5 = unaff_EDI & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
          *(undefined1 *)puVar7 = *(undefined1 *)puVar6;
          puVar6 = (undefined4 *)((int)puVar6 + 1);
          puVar7 = (undefined4 *)((int)puVar7 + 1);
        }
      }
    }
    else {
      thunk_FUN_0042ec60(s_Lock_sbuffer_during_write_failed_004df23c);
    }
    iVar4 = (**(code **)(*piVar1 + 0x4c))(piVar1,puStack_24,puStack_1c,puStack_18,unaff_EDI);
    if (iVar4 != 0) {
      thunk_FUN_0042ec60(s_Unlock_sbuffer_during_write_fail_004df210);
    }
  }
  return;
}

