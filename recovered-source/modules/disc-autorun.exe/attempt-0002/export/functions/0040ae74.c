/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040ae74 FUN_0040ae74
 * Signature and identifiers may be inferred. Body: 0040ae74-0040aff2
 * Decompiler message: 
 */

void FUN_0040ae74(int *param_1,LPCVOID param_2,byte *param_3,byte *param_4)

{
  DWORD DVar1;
  char *pcVar2;
  undefined4 uVar3;
  int iVar4;
  HINSTANCE hInstance;
  undefined *puVar5;
  UINT uID;
  byte *lpBuffer;
  byte local_45c [256];
  byte *local_35c;
  undefined1 local_358;
  char *local_354;
  undefined1 local_350;
  int local_34c;
  undefined1 local_348;
  char *local_344;
  undefined1 local_340;
  undefined *local_33c;
  undefined1 local_338;
  _MEMORY_BASIC_INFORMATION local_334;
  byte local_316 [256];
  byte local_216 [261];
  char local_111 [261];
  int local_c;
  byte *local_8;
  
  local_8 = param_3;
  VirtualQuery(param_2,&local_334,0x1c);
  if (local_334.State == 0x1000) {
    DVar1 = GetModuleFileNameA(local_334.AllocationBase,(LPSTR)local_216,0x105);
    if (DVar1 != 0) {
      local_c = (int)param_2 - (int)local_334.AllocationBase;
      goto LAB_0040aeea;
    }
  }
  GetModuleFileNameA(DAT_0047d4d8,(LPSTR)local_216,0x105);
  local_c = FUN_0040ae68((int)param_2);
LAB_0040aeea:
  pcVar2 = FUN_0040bc88(local_216,'\\');
  FUN_00408754(local_111,pcVar2 + 1,0x104);
  pcVar2 = "";
  puVar5 = &DAT_0040aff4;
  uVar3 = FUN_00402fbc(param_1,(int)&DAT_004072f0);
  if ((char)uVar3 != '\0') {
    pcVar2 = FUN_00403f2c((undefined *)param_1[1]);
    iVar4 = FUN_004086c4(pcVar2);
    if ((iVar4 != 0) && (pcVar2[iVar4 + -1] != '.')) {
      puVar5 = &DAT_0040aff8;
    }
  }
  iVar4 = 0x100;
  lpBuffer = local_316;
  uID = *(UINT *)(PTR_PTR_0047cdb4 + 4);
  hInstance = (HINSTANCE)FUN_00404f14((int)DAT_0047d4d8);
  LoadStringA(hInstance,uID,(LPSTR)lpBuffer,iVar4);
  FUN_00402d90(*param_1,local_45c);
  local_35c = local_45c;
  local_358 = 4;
  local_354 = local_111;
  local_350 = 6;
  local_34c = local_c;
  local_348 = 5;
  local_340 = 6;
  local_338 = 6;
  local_344 = pcVar2;
  local_33c = puVar5;
  FUN_00408e0c(local_8,param_4,local_316,4,&local_35c);
  FUN_004086c4((char *)local_8);
  return;
}

