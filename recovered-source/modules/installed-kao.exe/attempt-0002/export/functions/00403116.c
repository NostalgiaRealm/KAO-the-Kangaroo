/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00403116 thunk_FUN_00418250
 * Signature and identifiers may be inferred. Body: 00403116-0040311a
 * Decompiler message: 
 */

void __thiscall thunk_FUN_00418250(int param_1,uint param_2)

{
  undefined4 *puVar1;
  uint uVar2;
  uint uVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  
  if (*(uint *)(param_1 + 4) < param_2) {
    puVar1 = (undefined4 *)
             thunk_FUN_0049a380(param_2,0x3b,s__C__Tate_Tatuator_denis_asrc_arc_004ce1f7 + 1);
    if (*(undefined4 **)(param_1 + 8) != (undefined4 *)0x0) {
      uVar3 = *(uint *)(param_1 + 4);
      puVar4 = *(undefined4 **)(param_1 + 8);
      puVar5 = puVar1;
      for (uVar2 = uVar3 >> 2; uVar2 != 0; uVar2 = uVar2 - 1) {
        *puVar5 = *puVar4;
        puVar4 = puVar4 + 1;
        puVar5 = puVar5 + 1;
      }
      for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
        *(undefined1 *)puVar5 = *(undefined1 *)puVar4;
        puVar4 = (undefined4 *)((int)puVar4 + 1);
        puVar5 = (undefined4 *)((int)puVar5 + 1);
      }
      thunk_FUN_0049a740(*(undefined4 *)(param_1 + 8),0x3e,
                         s__C__Tate_Tatuator_denis_asrc_arc_004ce1f7 + 1);
    }
    *(undefined4 **)(param_1 + 8) = puVar1;
    *(uint *)(param_1 + 4) = param_2;
  }
  return;
}

