#include "Papyrus.h"

namespace
{
	constexpr auto SCRIPT_NAME = "GIT_Native";

	bool TestNativeBridge(RE::StaticFunctionTag*)
	{
		logs::info("[GoodsInTransitSKSE] TestNativeBridge called");

		return true;
	}

	RE::TESObjectREFR* CreateReferenceAtLocation(
		RE::StaticFunctionTag*,
		RE::TESForm* akBaseObject,
		RE::TESObjectCELL* akCell,
		float afX,
		float afY,
		float afZ,
		float afRotX,
		float afRotY,
		float afRotZ)
	{
		if (!akBaseObject) {
			logs::warn("[GoodsInTransitSKSE] CreateReferenceAtLocation failed: akBaseObject is None");
			return nullptr;
		}

		if (!akCell) {
			logs::warn(
				"[GoodsInTransitSKSE] CreateReferenceAtLocation failed: akCell is None, base={:08X}",
				akBaseObject->GetFormID());
			return nullptr;
		}

		auto* baseObject = akBaseObject->As<RE::TESBoundObject>();
		if (!baseObject) {
			logs::warn(
				"[GoodsInTransitSKSE] CreateReferenceAtLocation failed: base form is not a TESBoundObject, base={:08X}, cell={:08X}",
				akBaseObject->GetFormID(),
				akCell->GetFormID());
			return nullptr;
		}

		if (!akCell->IsInteriorCell()) {
			logs::warn(
				"[GoodsInTransitSKSE] CreateReferenceAtLocation failed: exterior/worldspace cells are not supported yet, base={:08X}, cell={:08X}",
				akBaseObject->GetFormID(),
				akCell->GetFormID());
			return nullptr;
		}

		auto* dataHandler = RE::TESDataHandler::GetSingleton();
		if (!dataHandler) {
			logs::warn(
				"[GoodsInTransitSKSE] CreateReferenceAtLocation failed: TESDataHandler is unavailable, base={:08X}, cell={:08X}",
				akBaseObject->GetFormID(),
				akCell->GetFormID());
			return nullptr;
		}

		const RE::NiPoint3 position{ afX, afY, afZ };
		const RE::NiPoint3 rotation{
			RE::deg_to_rad(afRotX),
			RE::deg_to_rad(afRotY),
			RE::deg_to_rad(afRotZ)
		};

		const auto handle = dataHandler->CreateReferenceAtLocation(
			baseObject,
			position,
			rotation,
			akCell,
			nullptr,
			nullptr,
			nullptr,
			RE::ObjectRefHandle(),
			false,
			true);

		auto createdRef = handle.get();
		if (!createdRef) {
			logs::warn(
				"[GoodsInTransitSKSE] CreateReferenceAtLocation failed: engine returned no reference, base={:08X}, cell={:08X}, pos=({}, {}, {})",
				akBaseObject->GetFormID(),
				akCell->GetFormID(),
				afX,
				afY,
				afZ);
			return nullptr;
		}

		logs::info(
			"[GoodsInTransitSKSE] CreateReferenceAtLocation succeeded: base={:08X}, cell={:08X}, pos=({}, {}, {}), ref={:08X}",
			akBaseObject->GetFormID(),
			akCell->GetFormID(),
			afX,
			afY,
			afZ,
			createdRef->GetFormID());

		return createdRef.get();
	}

	bool DeleteReference(RE::StaticFunctionTag*, RE::TESObjectREFR* akReference)
	{
		if (!akReference) {
			logs::warn("[GoodsInTransitSKSE] DeleteReference failed: akReference is None");
			return false;
		}

		const auto formID = akReference->GetFormID();
		if (!akReference->IsDynamicForm()) {
			logs::warn("[GoodsInTransitSKSE] DeleteReference failed: reference is not dynamic, ref={:08X}", formID);
			return false;
		}

		if (akReference->IsMarkedForDeletion()) {
			logs::info("[GoodsInTransitSKSE] DeleteReference succeeded: ref={:08X}", formID);
			return true;
		}

		akReference->Disable();
		akReference->SetDelete(true);

		if (!akReference->IsMarkedForDeletion()) {
			logs::warn("[GoodsInTransitSKSE] DeleteReference failed: reference was not marked for deletion, ref={:08X}", formID);
			return false;
		}

		logs::info("[GoodsInTransitSKSE] DeleteReference succeeded: ref={:08X}", formID);

		return true;
	}
}

namespace Papyrus
{
	bool Register(RE::BSScript::IVirtualMachine* a_vm)
	{
		a_vm->RegisterFunction("TestNativeBridge", SCRIPT_NAME, TestNativeBridge, true);
		a_vm->RegisterFunction("CreateReferenceAtLocation", SCRIPT_NAME, CreateReferenceAtLocation, true);
		a_vm->RegisterFunction("DeleteReference", SCRIPT_NAME, DeleteReference, true);

		return true;
	}
}
