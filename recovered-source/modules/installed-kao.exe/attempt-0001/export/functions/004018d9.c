/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004018d9 thunk_FUN_004960c0
 * Signature and identifiers may be inferred. Body: 004018d9-004018dd
 * Decompiler message: 
 */

undefined4 thunk_FUN_004960c0(undefined4 param_1,int param_2)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  uint uVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  
  uVar1 = thunk_FUN_00453440(param_1,&DAT_00522c90,param_2,(param_2 != 2) - 1U & 3,1);
  uVar3 = DAT_005c8be4;
  puVar2 = DAT_005c8bdc;
  if (DAT_005c8be0 == DAT_005c8be4) {
    DAT_005c8be4 = DAT_005c8be4 + 0x40;
    puVar2 = (undefined4 *)
             thunk_FUN_0049a380(DAT_005c8be4 * 4,0x81,s_C__Tate_Tatuator_denis_asrc_prtc_004de884);
    if (DAT_005c8bdc != (undefined4 *)0x0) {
      puVar5 = DAT_005c8bdc;
      puVar6 = puVar2;
      for (uVar3 = uVar3 & 0x3fffffff; uVar3 != 0; uVar3 = uVar3 - 1) {
        *puVar6 = *puVar5;
        puVar5 = puVar5 + 1;
        puVar6 = puVar6 + 1;
      }
      for (iVar4 = 0; iVar4 != 0; iVar4 = iVar4 + -1) {
        *(undefined1 *)puVar6 = *(undefined1 *)puVar5;
        puVar5 = (undefined4 *)((int)puVar5 + 1);
        puVar6 = (undefined4 *)((int)puVar6 + 1);
      }
      thunk_FUN_0049a740(DAT_005c8bdc,0x84,s_C__Tate_Tatuator_denis_asrc_prtc_004de884);
    }
  }
  DAT_005c8bdc = puVar2;
  DAT_005c8bdc[DAT_005c8be0] = uVar1;
  DAT_005c8be0 = DAT_005c8be0 + 1;
  return uVar1;
}

