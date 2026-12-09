/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045c5ec FUN_0045c5ec
 * Signature and identifiers may be inferred. Body: 0045c5ec-0045c684
 * Decompiler message: 
 */

void FUN_0045c5ec(int param_1)

{
  int iVar1;
  int iVar2;
  undefined1 *puVar3;
  
  iVar1 = (*(code *)**(undefined4 **)(param_1 + 4))(param_1,1,0x580);
  puVar3 = (undefined1 *)(iVar1 + 0x100);
  *(undefined1 **)(param_1 + 0x136) = puVar3;
  FUN_004592ec();
  iVar2 = 0;
  do {
    *puVar3 = (char)iVar2;
    iVar2 = iVar2 + 1;
    puVar3 = puVar3 + 1;
  } while (iVar2 < 0x100);
  iVar2 = 0x80;
  puVar3 = (undefined1 *)(iVar1 + 0x200);
  do {
    *puVar3 = 0xff;
    iVar2 = iVar2 + 1;
    puVar3 = puVar3 + 1;
  } while (iVar2 < 0x200);
  FUN_004592ec();
  FUN_00459304();
  return;
}

