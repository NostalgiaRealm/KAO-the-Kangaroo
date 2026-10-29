/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045c08c FUN_0045c08c
 * Signature and identifiers may be inferred. Body: 0045c08c-0045c0b8;0045c0bb-0045c144
 * Decompiler message: 
 */

undefined4 FUN_0045c08c(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  if (*(int *)(param_1 + 0x10) != 0xcc) {
    (*(code *)**(undefined4 **)(param_1 + 0x196))();
    *(undefined4 *)(param_1 + 0x88) = 0;
    *(undefined4 *)(param_1 + 0x10) = 0xcc;
  }
  do {
    if (*(int *)(*(int *)(param_1 + 0x196) + 8) == 0) {
      uVar2 = 0xce;
      if (*(int *)(param_1 + 0x40) == 0) {
        uVar2 = 0xcd;
      }
      *(undefined4 *)(param_1 + 0x10) = uVar2;
      return 1;
    }
    while (*(uint *)(param_1 + 0x88) < *(uint *)(param_1 + 0x70)) {
      iVar1 = *(int *)(param_1 + 8);
      if (iVar1 != 0) {
        *(uint *)(iVar1 + 4) = *(uint *)(param_1 + 0x88);
        *(undefined4 *)(iVar1 + 8) = *(undefined4 *)(param_1 + 0x70);
        (*(code *)**(undefined4 **)(param_1 + 8))();
      }
      iVar1 = *(int *)(param_1 + 0x88);
      (**(code **)(*(int *)(param_1 + 0x19a) + 4))(param_1,0,param_1 + 0x88,0);
      if (iVar1 == *(int *)(param_1 + 0x88)) {
        return 0;
      }
    }
    (**(code **)(*(int *)(param_1 + 0x196) + 4))();
    (*(code *)**(undefined4 **)(param_1 + 0x196))();
    *(undefined4 *)(param_1 + 0x88) = 0;
  } while( true );
}

