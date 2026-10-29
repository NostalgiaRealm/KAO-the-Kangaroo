/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004026f8 thunk_FUN_00418140
 * Signature and identifiers may be inferred. Body: 004026f8-004026fc
 * Decompiler message: 
 */

void __thiscall thunk_FUN_00418140(int *param_1,undefined4 *param_2,uint param_3)

{
  undefined4 *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  
  if (*param_1 == 1) {
    puVar1 = (undefined4 *)(param_1[2] + param_1[4]);
    puVar5 = param_2;
    for (uVar2 = param_3 >> 2; uVar2 != 0; uVar2 = uVar2 - 1) {
      *puVar5 = *puVar1;
      puVar1 = puVar1 + 1;
      puVar5 = puVar5 + 1;
    }
    for (uVar2 = param_3 & 3; uVar2 != 0; uVar2 = uVar2 - 1) {
      *(undefined1 *)puVar5 = *(undefined1 *)puVar1;
      puVar1 = (undefined4 *)((int)puVar1 + 1);
      puVar5 = (undefined4 *)((int)puVar5 + 1);
    }
    param_1[4] = param_1[4] + param_3;
  }
  if (*param_1 == 2) {
    if ((uint)param_1[1] < param_1[4] + param_3) {
      uVar2 = param_1[4] + param_3 + 0x400;
      if ((uint)param_1[1] < uVar2) {
        puVar1 = (undefined4 *)
                 thunk_FUN_0049a380(uVar2,0x3b,s__C__Tate_Tatuator_denis_asrc_arc_004ce1f7 + 1);
        if ((undefined4 *)param_1[2] != (undefined4 *)0x0) {
          uVar4 = param_1[1];
          puVar5 = (undefined4 *)param_1[2];
          puVar6 = puVar1;
          for (uVar3 = uVar4 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
            *puVar6 = *puVar5;
            puVar5 = puVar5 + 1;
            puVar6 = puVar6 + 1;
          }
          for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
            *(undefined1 *)puVar6 = *(undefined1 *)puVar5;
            puVar5 = (undefined4 *)((int)puVar5 + 1);
            puVar6 = (undefined4 *)((int)puVar6 + 1);
          }
          thunk_FUN_0049a740(param_1[2],0x3e,s__C__Tate_Tatuator_denis_asrc_arc_004ce1f7 + 1);
        }
        param_1[2] = (int)puVar1;
        param_1[1] = uVar2;
      }
    }
    puVar1 = (undefined4 *)(param_1[2] + param_1[4]);
    for (uVar2 = param_3 >> 2; uVar2 != 0; uVar2 = uVar2 - 1) {
      *puVar1 = *param_2;
      param_2 = param_2 + 1;
      puVar1 = puVar1 + 1;
    }
    for (uVar2 = param_3 & 3; uVar2 != 0; uVar2 = uVar2 - 1) {
      *(undefined1 *)puVar1 = *(undefined1 *)param_2;
      param_2 = (undefined4 *)((int)param_2 + 1);
      puVar1 = (undefined4 *)((int)puVar1 + 1);
    }
    param_1[4] = param_1[4] + param_3;
  }
  return;
}

