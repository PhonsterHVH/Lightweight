#include "Menu.h"
#include "../../../Core/Core.h"

#include "Components.h"
#include "../Notifications/Notifications.h"
#include "../../Configs/Configs.h"
#include "../../Binds/Binds.h"
#include "../../Visuals/Groups/Groups.h"
#include "../../Players/PlayerUtils.h"
#include "../../Spectate/Spectate.h"
#include "../../Resolver/Resolver.h"
#include "../../Visuals/Visuals.h"
#include "../../Misc/Misc.h"
#include "../../Output/Output.h"
#include "../../World/World.h"
#include "../../Simulation/ProjectileSimulation/ProjectileSimulation.h"

#include <filesystem>
#include <system_error>
#include <cstdint>

void CMenu::DrawMenu()
{
	using namespace ImGui;

	if (static bool bSetPosition = false; !bSetPosition)
	{
		SetNextWindowPos((GetIO().DisplaySize - ImVec2(H::Draw.Scale(1000), H::Draw.Scale(600))) / 2, ImGuiCond_FirstUseEver);
		SetNextWindowSize({ H::Draw.Scale(1000), H::Draw.Scale(600) }, ImGuiCond_FirstUseEver);
		bSetPosition = true;
	}

	PushStyleVar(ImGuiStyleVar_WindowMinSize, { H::Draw.Scale(850), H::Draw.Scale(520) });
	if (Begin("Main", nullptr, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoBackground))
	{
		const ImVec2 vWindowSize = GetWindowSize();
		const ImVec2 vDrawPos = GetDrawPos();
		ImDrawList* pDrawList = GetWindowDrawList();
		const float flMargin = H::Draw.Scale(8);
		const float flTitleHeight = H::Draw.Scale(36);
		const float flNavHeight = H::Draw.Scale(42);
		const float flSubTabHeight = H::Draw.Scale(26);
		const float flFooterHeight = H::Draw.Scale(40);
		const float flNavY = flTitleHeight + H::Draw.Scale(3);
		const float flTabWidth = (vWindowSize.x - flMargin * 2.f) / 7.f;

		static int iTab = 0;
		static int iAimbotTab = 0;
		static int iVisualsTab = 0;
		static int iMiscTab = 0;
		static int iLogsTab = 0;
		static std::string sSearch = {};

		iTab = std::clamp(iTab, 0, 5);
		iAimbotTab = std::clamp(iAimbotTab, 0, 1);
		iVisualsTab = std::clamp(iVisualsTab, 0, 3);
		iMiscTab = std::clamp(iMiscTab, 0, 4);
		iLogsTab = std::clamp(iLogsTab, 0, 1);

		Bind_t tBind;
		if (!F::Binds.GetBind(CurrentBind, &tBind))
			CurrentBind = DEFAULT_BIND;

		pDrawList->AddRectFilled(vDrawPos, vDrawPos + vWindowSize, F::Render.Background0, H::Draw.Scale(4));
		pDrawList->AddRectFilled(
			vDrawPos + ImVec2(H::Draw.Scale(1), flNavY + flNavHeight + H::Draw.Scale(4)),
			vDrawPos + ImVec2(vWindowSize.x - H::Draw.Scale(1), vWindowSize.y - flFooterHeight),
			F::Render.Background1
		);
		pDrawList->AddRectFilled(
			vDrawPos + ImVec2(flMargin, flTitleHeight),
			vDrawPos + ImVec2(vWindowSize.x - flMargin, flTitleHeight + H::Draw.Scale(1)),
			F::Render.Background2
		);
		pDrawList->AddRectFilled(
			vDrawPos + ImVec2(flMargin, flNavY + flNavHeight - H::Draw.Scale(1)),
			vDrawPos + ImVec2(vWindowSize.x - flMargin, flNavY + flNavHeight),
			F::Render.Background2
		);
		pDrawList->AddRectFilled(
			vDrawPos + ImVec2(flMargin, vWindowSize.y - flFooterHeight),
			vDrawPos + ImVec2(vWindowSize.x - flMargin, vWindowSize.y - flFooterHeight + H::Draw.Scale(1)),
			F::Render.Background2
		);

		const bool bEditingBind = CurrentBind != DEFAULT_BIND;
		SetCursorPos({ 0.f, 0.f });
		InvisibleButton("##MenuTitleDrag", { vWindowSize.x - (bEditingBind ? H::Draw.Scale(42) : 0.f), flTitleHeight });
		if (IsItemActive())
			SetWindowPos(GetWindowPos() + GetIO().MouseDelta);

		std::string sMenuTitle = bEditingBind ? std::format("Editing bind: {}", tBind.m_sName) : Vars::Menu::CheatTitle.Value;
		if (sMenuTitle.empty())
			sMenuTitle = "Lightweight";
		SetCursorPos({ H::Draw.Scale(12), (flTitleHeight - H::Draw.Scale(18)) * 0.5f });
		PushFont(F::Render.FontLarge);
		PushStyleColor(ImGuiCol_Text, F::Render.Accent.Value);
		FText(TruncateText(sMenuTitle, static_cast<int>(vWindowSize.x - H::Draw.Scale(bEditingBind ? 64 : 24)), F::Render.FontLarge).c_str());
		PopStyleColor();
		PopFont();
		if (bEditingBind)
		{
			SetCursorPos({ vWindowSize.x - H::Draw.Scale(34), (flTitleHeight - H::Draw.Scale(24)) * 0.5f });
			if (IconButton(ICON_MD_CANCEL))
				CurrentBind = DEFAULT_BIND;
			FTooltip("Stop editing bind");
		}

		PushFont(F::Render.FontBold);
		FTabs(
			{ "AIMBOT", "HVH", "VISUALS", "MISC", "PLAYERLIST", "LOGS" },
			&iTab,
			{ flTabWidth, flNavHeight },
			{ flMargin, flNavY },
			FTabsEnum::AlignLeft | FTabsEnum::BarBottom | FTabsEnum::BarAlignContent,
			{ ICON_MD_PERSON, ICON_MD_BOLT, ICON_MD_VISIBILITY, ICON_MD_TUNE, ICON_MD_GROUP, ICON_MD_ARTICLE },
			{}, {}, {}, {}, H::Draw.Scale(50), H::Draw.Scale(1)
		);

		{
			const ImVec2 vSkinsPos = { flMargin + flTabWidth * 6.f, flNavY };
			ImVec2 vSkinsSize = { flTabWidth, flNavHeight };
			ImVec2 vSkinsScreenPos = vDrawPos + vSkinsPos;
			const bool bSkinsHovered = IsMouseWithin(vSkinsScreenPos.x, vSkinsScreenPos.y, vSkinsSize.x, vSkinsSize.y);

			PushStyleColor(ImGuiCol_Text, F::Render.Inactive.Value);
			SetCursorPos(vSkinsPos + ImVec2(H::Draw.Scale(12), (flNavHeight - H::Draw.Scale(16)) * 0.5f));
			IconImage(ICON_MD_CHECKROOM);
			SetCursorPos(vSkinsPos + ImVec2(H::Draw.Scale(36), (flNavHeight - FCalcTextSize("SKINS", F::Render.FontBold).y) * 0.5f));
			TextUnformatted("SKINS");
			PopStyleColor();

			FTooltip("Coming soon", bSkinsHovered, 300.f, F::Render.FontSmall, &vSkinsScreenPos, &vSkinsSize);
		}
		PopFont();

		const std::vector<const char*>* pSubTabs = nullptr;
		int* pSubTab = nullptr;
		switch (iTab)
		{
		case 0: { static const std::vector<const char*> vTabs = { "General", "Draw" }; pSubTabs = &vTabs; pSubTab = &iAimbotTab; break; }
		case 2: { static const std::vector<const char*> vTabs = { "Entities", "World", "Other", "Menu" }; pSubTabs = &vTabs; pSubTab = &iVisualsTab; break; }
		case 3: { static const std::vector<const char*> vTabs = { "Main", "Configs", "Binds", "Materials", "Extra" }; pSubTabs = &vTabs; pSubTab = &iMiscTab; break; }
		case 5: { static const std::vector<const char*> vTabs = { "Settings", "Output" }; pSubTabs = &vTabs; pSubTab = &iLogsTab; break; }
		}

		const bool bHasSubTabs = pSubTabs && pSubTab && pSubTabs->size() > 1;
		const float flHeaderHeight = flNavY + flNavHeight + (bHasSubTabs ? flSubTabHeight : H::Draw.Scale(4));
		if (bHasSubTabs)
		{
			pDrawList->AddRectFilled(
				vDrawPos + ImVec2(flMargin, flNavY + flNavHeight),
				vDrawPos + ImVec2(vWindowSize.x - flMargin, flHeaderHeight),
				F::Render.Background0
			);
			pDrawList->AddRectFilled(
				vDrawPos + ImVec2(flMargin, flHeaderHeight - H::Draw.Scale(1)),
				vDrawPos + ImVec2(vWindowSize.x - flMargin, flHeaderHeight),
				F::Render.Background2
			);
			PushFont(F::Render.FontBold);
			FTabs(
				*pSubTabs,
				pSubTab,
				{ H::Draw.Scale(24), flSubTabHeight },
				{ flMargin, flNavY + flNavHeight },
				FTabsEnum::AlignLeft | FTabsEnum::BarBottom | FTabsEnum::Fit | FTabsEnum::BarAlignContent,
				{}, {}, {}, {}, {}, H::Draw.Scale(20), H::Draw.Scale(1)
			);
			PopFont();
		}

		const bool bSearch = !sSearch.empty();
		if (bSearch && IsMouseReleased(ImGuiMouseButton_Left) && !IsAnyItemHovered()
			&& IsMouseWithin(vDrawPos.x, vDrawPos.y + flHeaderHeight, vWindowSize.x, vWindowSize.y - flHeaderHeight - flFooterHeight))
			sSearch.clear();

		const bool bShowGroupSidebar = !bSearch && iTab == 2 && iVisualsTab == 0;
		const float flSidebarWidth = bShowGroupSidebar ? H::Draw.Scale(235) : 0.f;
		const float flPageY = flHeaderHeight;
		const float flPageHeight = vWindowSize.y - flHeaderHeight - flFooterHeight;
		if (bShowGroupSidebar)
		{
			pDrawList->AddRectFilled(
				vDrawPos + ImVec2(H::Draw.Scale(1), flPageY),
				vDrawPos + ImVec2(flSidebarWidth, vWindowSize.y - flFooterHeight),
				F::Render.Background0
			);
			pDrawList->AddRectFilled(
				vDrawPos + ImVec2(flSidebarWidth, flPageY),
				vDrawPos + ImVec2(flSidebarWidth + H::Draw.Scale(1), vWindowSize.y - flFooterHeight),
				F::Render.Background2
			);
		}

		PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0);
		PushStyleVar(ImGuiStyleVar_WindowPadding, { H::Draw.Scale(8), H::Draw.Scale(8) });

		if (bShowGroupSidebar)
		{
			SetCursorPos({ 0, flPageY });
			if (BeginChild("ESPGroupSidebar", { flSidebarWidth, flPageHeight }, ImGuiChildFlags_AlwaysUseWindowPadding))
				DrawESPGroupSidebar();
			EndChild();
		}

		SetCursorPos({ flSidebarWidth, flPageY });
		if (BeginChild("Page", { vWindowSize.x - flSidebarWidth, flPageHeight }, ImGuiChildFlags_AlwaysUseWindowPadding))
		{
			if (bSearch)
				MenuSearch(sSearch);
			else
			{
				switch (iTab)
				{
				case 0: MenuAimbot(iAimbotTab); break;
				case 1: MenuHVH(); break;
				case 2:
					switch (iVisualsTab)
					{
					case 0: MenuVisuals(0); break;
					case 1: MenuVisuals(3); break;
					case 2: MenuVisuals(1); break;
					case 3: MenuVisuals(2); break;
					}
					break;
				case 3:
					if (!iMiscTab) MenuMisc();
					else MenuSettings(iMiscTab - 1);
					break;
				case 4: MenuLogs(0); break;
				case 5: MenuLogs(iLogsTab + 1); break;
				}
			}
		}
		EndChild();
		PopStyleVar(2);

		const float flFooterY = vWindowSize.y - flFooterHeight;
		const float flButtonY = flFooterY + (flFooterHeight - H::Draw.Scale(28)) * 0.5f;
		SetCursorPos({ H::Draw.Scale(10), flFooterY + (flFooterHeight - H::Draw.Scale(24)) * 0.5f });
		if (IconButton(ICON_MD_FOLDER))
			OpenPopup("QuickConfigBrowser");
		FTooltip("Quick config browser");

		if (IsPopupOpen("QuickConfigBrowser"))
		{
			SetNextWindowPos(GetWindowPos() + ImVec2(H::Draw.Scale(8), flFooterY - H::Draw.Scale(308)), ImGuiCond_Appearing);
			SetNextWindowSize({ H::Draw.Scale(380), H::Draw.Scale(300) }, ImGuiCond_Appearing);
			DrawQuickConfigPopup();
		}

		SetCursorPos({ H::Draw.Scale(40), flFooterY + (flFooterHeight - H::Draw.Scale(24)) * 0.5f });
		if (IconButton(ICON_MD_SAVE))
		{
			const std::string sCurrentConfig = F::Configs.m_sCurrentConfig;
			const std::string sCurrentVisuals = F::Configs.m_sCurrentVisuals;
			if (!sCurrentConfig.empty())
				F::Configs.SaveConfig(sCurrentConfig);
			if (!sCurrentVisuals.empty())
				F::Configs.SaveVisual(sCurrentVisuals);
		}
		FTooltip("Save current config and visuals");

		SetCursorPos({ H::Draw.Scale(78), flButtonY });
		if (FButton("Full Update", FButtonEnum::NoUpper, { 112, 28 }))
			I::EngineClient->ClientCmd_Unrestricted("cl_fullupdate");

		SetCursorPos({ H::Draw.Scale(198), flButtonY });
		PushDisabled(!F::Materials.m_bLoaded);
		{
			if (FButton("Fix Materials", FButtonEnum::NoUpper, { 120, 28 }))
				F::Materials.ReloadMaterials();
		}
		PopDisabled();
		FTooltip("Reload custom materials", IsItemHovered());

		SetCursorPos({ H::Draw.Scale(326), flButtonY });
		if (FButton("Uninject", FButtonEnum::NoUpper, { 92, 28 }))
			U::Core.m_bUnload = true;

		SetCursorPos({ vWindowSize.x - H::Draw.Scale(198), flButtonY });
		FInputText("Search...", sSearch, H::Draw.Scale(188), ImGuiInputTextFlags_None);

		End();
	}
	PopStyleVar();
}

void CMenu::DrawESPGroupSidebar()
{
	using namespace ImGui;

	static std::string sStaticName;
	static int iDragging = -1;

	if (Section("Active Groups"))
		FDropdown(Vars::ESP::ActiveGroups, FDropdownEnum::Multi);
	EndSection();

	if (Section("Groups"))
	{
		PushDisabled(F::Groups.m_vGroups.size() >= CGroups::MaxGroups);
		FSDropdown("Name", &sStaticName, {}, FSDropdownEnum::AutoUpdate);
		PushDisabled(Disabled || sStaticName.empty());
		if (FButton("Create", FButtonEnum::Fit, { GetContentRegionAvail().x, H::Draw.Scale(36) }))
		{
			Group_t tGroup = {};
			tGroup.m_sName = sStaticName;
			F::Groups.Insert(F::Groups.m_vGroups.size(), tGroup, true);
			sStaticName.clear();
			m_iCurrentGroup = F::Groups.m_vGroups.empty() ? 0 : F::Groups.m_vGroups.size() - 1;
		}
		PopDisabled();
		PopDisabled();

		PushStyleColor(ImGuiCol_Text, F::Render.Inactive.Value);
		FText("Groups");
		PopStyleColor();

		const float flRowHeight = H::Draw.Scale(28);
		const float flRowGap = H::Draw.Scale(8);
		const float flRowStep = flRowHeight + flRowGap + H::Draw.Scale(1);
		const float flWidth = GetContentRegionAvail().x;
		const float flStartY = GetCursorScreenPos().y;

		if (F::Groups.m_vGroups.empty())
		{
			PushStyleColor(ImGuiCol_Text, F::Render.Inactive.Value);
			FText("No groups created");
			PopStyleColor();
			m_iCurrentGroup = 0;
		}
		else
		{
			m_iCurrentGroup = std::min(m_iCurrentGroup, F::Groups.m_vGroups.size() - 1);

			if (!IsMouseDown(ImGuiMouseButton_Left))
				iDragging = -1;
			else if (iDragging != -1)
			{
				const int iTo = std::clamp(
					static_cast<int>(floorf((GetMousePos().y - flStartY) / flRowStep)),
					0,
					static_cast<int>(F::Groups.m_vGroups.size() - 1)
				);
				if (iDragging != iTo)
				{
					F::Groups.Move(iDragging, iTo);
					if (m_iCurrentGroup == static_cast<size_t>(iDragging))
						m_iCurrentGroup = static_cast<size_t>(iTo);
					else if (m_iCurrentGroup < static_cast<size_t>(iDragging) && m_iCurrentGroup >= static_cast<size_t>(iTo))
						++m_iCurrentGroup;
					else if (m_iCurrentGroup > static_cast<size_t>(iDragging) && m_iCurrentGroup <= static_cast<size_t>(iTo))
						--m_iCurrentGroup;
					iDragging = iTo;
				}
			}

			for (size_t iGroup = 0; iGroup < F::Groups.m_vGroups.size();)
			{
				auto& tGroup = F::Groups.m_vGroups[iGroup];
				const ImVec2 vOriginalPos = { GetStyle().WindowPadding.x, GetCursorPosY() };
				const ImVec2 vDrawRowPos = GetWindowPos() + vOriginalPos;
				const ImColor tColor = ColorByteToFloat(
					tGroup.m_tColor.Lerp(Vars::Menu::Theme::Background.Value, 0.5f, LerpEnum::NoAlpha)
				);

				if (m_iCurrentGroup != iGroup)
					GetWindowDrawList()->AddRectFilled(vDrawRowPos, vDrawRowPos + ImVec2(flWidth, flRowHeight), tColor, H::Draw.Scale(4));
				else
				{
					const ImColor tSelected = { tColor.Value.x * 1.1f, tColor.Value.y * 1.1f, tColor.Value.z * 1.1f, tColor.Value.w };
					GetWindowDrawList()->AddRectFilled(vDrawRowPos, vDrawRowPos + ImVec2(flWidth, flRowHeight), tSelected, H::Draw.Scale(4));
					const ImColor tBorder = ColorByteToFloat(
						tGroup.m_tColor.Lerp(Vars::Menu::Theme::Background.Value, 0.25f, LerpEnum::NoAlpha)
					);
					const float flInset = H::Draw.Scale(0.5f) - 0.5f;
					GetWindowDrawList()->AddRect(
						vDrawRowPos + ImVec2(flInset, flInset),
						vDrawRowPos + ImVec2(flWidth - flInset, flRowHeight - flInset),
						tBorder, H::Draw.Scale(4), ImDrawFlags_None, H::Draw.Scale()
					);
				}

				const std::uint32_t uActiveGroups = static_cast<std::uint32_t>(Vars::ESP::ActiveGroups.Value);
				SetCursorPos(vOriginalPos + ImVec2(H::Draw.Scale(9), H::Draw.Scale(7)));
				PushTransparent(!(uActiveGroups & (std::uint32_t{ 1 } << iGroup)), true);
				FText(TruncateText(tGroup.m_sName, flWidth - H::Draw.Scale(36)).c_str());
				PopTransparent(1, 1);

				SetCursorPos(vOriginalPos + ImVec2(flWidth - H::Draw.Scale(26), H::Draw.Scale(2)));
				const bool bDelete = IconButton(ICON_MD_DELETE);
				bool bDuplicate = false;

				SetCursorPos(vOriginalPos);
				const bool bClicked = Button(std::format("##Group{}", iGroup).c_str(), { flWidth, flRowHeight });
				const bool bContext = IsItemClicked(ImGuiMouseButton_Right);
				if (bClicked)
					m_iCurrentGroup = iGroup;
				else if (bContext)
					OpenPopup(std::format("ESPGroupContext{}", iGroup).c_str());
				else if (iDragging == -1 && IsItemHovered() && IsMouseDown(ImGuiMouseButton_Left))
					iDragging = static_cast<int>(iGroup);

				if (FBeginPopup(std::format("ESPGroupContext{}", iGroup).c_str()))
				{
					static std::string sRename;
					const bool bEnter = FInputText("Name...", sRename, H::Draw.Scale(180), ImGuiInputTextFlags_EnterReturnsTrue);
					if (!IsItemFocused())
						sRename = tGroup.m_sName;
					if (bEnter && !sRename.empty())
						tGroup.m_sName = sRename;

					PushDisabled(F::Groups.m_vGroups.size() >= CGroups::MaxGroups);
					bDuplicate = FButton("Duplicate", FButtonEnum::Fit);
					PopDisabled();
					EndPopup();
				}

				if (bDelete)
				{
					F::Groups.Remove(iGroup);
					if (m_iCurrentGroup > iGroup)
						--m_iCurrentGroup;
					else if (m_iCurrentGroup == iGroup && m_iCurrentGroup >= F::Groups.m_vGroups.size())
						m_iCurrentGroup = F::Groups.m_vGroups.empty() ? 0 : F::Groups.m_vGroups.size() - 1;
					iDragging = -1;
					continue;
				}
				if (bDuplicate)
				{
					const bool bWasActive = (uActiveGroups & (std::uint32_t{ 1 } << iGroup)) != 0;
					Group_t tDuplicate = tGroup;
					tDuplicate.m_sName += " duplicate";
					F::Groups.Insert(iGroup + 1, tDuplicate, bWasActive);
					m_iCurrentGroup = iGroup + 1;
					iGroup += 2;
				}
				else
					++iGroup;

				SetCursorPosY(vOriginalPos.y + flRowHeight + flRowGap);
				Dummy({ 0.f, H::Draw.Scale(1) });
			}
		}
	}
	EndSection();
}

void CMenu::DrawQuickConfigPopup()
{
	using namespace ImGui;

	static int iConfigType = 0;
	static std::string sNewConfigName;
	static std::string sPendingDelete;
	static int iPendingDeleteType = 0;

	if (!FBeginPopup("QuickConfigBrowser"))
		return;

	PushFont(F::Render.FontBold);
	FText("QUICK CONFIGS");
	PopFont();
	FTabs(
		{ "CONFIG", "VISUALS" }, &iConfigType,
		{ H::Draw.Scale(18), H::Draw.Scale(25) }, GetCursorPos(),
		FTabsEnum::Fit | FTabsEnum::BarBottom,
		{}, {}, {}, {}, {}, H::Draw.Scale(7), H::Draw.Scale(1)
	);
	Divider(H::Draw.Scale(5), H::Draw.Scale(5));

	const bool bVisual = iConfigType != 0;
	const std::string& sPath = bVisual ? F::Configs.m_sVisualsPath : F::Configs.m_sConfigPath;
	const std::string& sCurrent = bVisual ? F::Configs.m_sCurrentVisuals : F::Configs.m_sCurrentConfig;

	FInputText("Config name...", sNewConfigName, H::Draw.Scale(205));
	PushDisabled(sNewConfigName.empty() || sNewConfigName == "." || sNewConfigName == ".."
		|| sNewConfigName.find_first_of("\\/:*") != std::string::npos);
	if (FButton("Create", FButtonEnum::NoUpper | FButtonEnum::SameLine, { 76, 30 }))
	{
		std::error_code ec;
		const auto tFile = std::filesystem::path(sPath) / (sNewConfigName + F::Configs.m_sConfigExtension);
		if (!std::filesystem::exists(tFile, ec))
		{
			if (bVisual)
				F::Configs.SaveVisual(sNewConfigName);
			else
				F::Configs.SaveConfig(sNewConfigName);
			sNewConfigName.clear();
		}
	}
	PopDisabled();

	const ImVec2 vListSize = { 0.f, H::Draw.Scale(140) };
	if (BeginChild("QuickConfigEntries", vListSize, ImGuiChildFlags_AlwaysUseWindowPadding))
	{
		std::vector<std::string> vConfigNames;
		std::error_code ec;
		for (std::filesystem::directory_iterator it(sPath, ec), end; !ec && it != end; it.increment(ec))
		{
			if (!it->is_regular_file(ec) || it->path().extension() != F::Configs.m_sConfigExtension)
				continue;
			std::string sName = it->path().stem().string();
			if (!sName.empty())
				vConfigNames.push_back(std::move(sName));
		}
		std::sort(vConfigNames.begin(), vConfigNames.end(), [](const std::string& a, const std::string& b)
		{
			if (a == "default") return true;
			if (b == "default") return false;
			return a < b;
		});

		if (vConfigNames.empty())
		{
			PushStyleColor(ImGuiCol_Text, F::Render.Inactive.Value);
			FText("No configs found");
			PopStyleColor();
		}

		for (const std::string& sName : vConfigNames)
		{
			const bool bCurrent = sName == sCurrent;
			const ImVec2 vRowPos = GetCursorPos();
			SetCursorPos(vRowPos + ImVec2(0, H::Draw.Scale(2)));
			if (IconButton(bCurrent ? ICON_MD_REFRESH : ICON_MD_DOWNLOAD))
			{
				if (bVisual) F::Configs.LoadVisual(sName);
				else F::Configs.LoadConfig(sName);
			}
			FTooltip(bVisual ? "Load visual config" : "Load config");

			SetCursorPos(vRowPos + ImVec2(H::Draw.Scale(34), H::Draw.Scale(7)));
			PushStyleColor(ImGuiCol_Text, bCurrent ? F::Render.Active.Value : F::Render.Inactive.Value);
			FText(TruncateText(sName, GetWindowWidth() - GetStyle().WindowPadding.x * 2.f - H::Draw.Scale(112)).c_str());
			PopStyleColor();

			SetCursorPos(vRowPos + ImVec2(GetWindowWidth() - H::Draw.Scale(58), H::Draw.Scale(2)));
			if (IconButton(ICON_MD_DELETE))
			{
				sPendingDelete = sName;
				iPendingDeleteType = iConfigType;
				OpenPopup("QuickConfigDeleteConfirm");
			}
			FTooltip("Delete config");

			SetCursorPos(vRowPos + ImVec2(GetWindowWidth() - H::Draw.Scale(29), H::Draw.Scale(2)));
			if (IconButton(ICON_MD_SAVE))
			{
				if (bVisual) F::Configs.SaveVisual(sName);
				else F::Configs.SaveConfig(sName);
			}
			FTooltip("Save config");

			SetCursorPos(vRowPos);
			Dummy({ 0.f, H::Draw.Scale(28) });
		}
	}
	EndChild();

	PushStyleColor(ImGuiCol_Text, F::Render.Inactive.Value);
	FText(std::format("Current: {}", sCurrent.empty() ? "none" : sCurrent).c_str());
	PopStyleColor();

	if (FBeginPopupModal("QuickConfigDeleteConfirm"))
	{
		FText(std::format("Delete '{}' ?", sPendingDelete).c_str());
		PushDisabled(iPendingDeleteType == 0 && sPendingDelete == "default");
		if (FButton("Delete", FButtonEnum::Left))
		{
			if (iPendingDeleteType == 0) F::Configs.DeleteConfig(sPendingDelete);
			else F::Configs.DeleteVisual(sPendingDelete);
			CloseCurrentPopup();
		}
		PopDisabled();
		if (FButton("Cancel", FButtonEnum::Right | FButtonEnum::SameLine))
			CloseCurrentPopup();
		EndPopup();
	}

	EndPopup();
}

#pragma region Tabs
void CMenu::MenuAimbot(int iTab)
{
	using namespace ImGui;

	switch (iTab)
	{
	case 0:
	{
		if (BeginTable("AimbotTable", 2))
		{
			TableNextColumn();
			{
				if (Section("General"))
				{
					FDropdown(Vars::Aimbot::General::AimType, FDropdownEnum::Left);
					FDropdown(Vars::Aimbot::General::TargetSelection, FDropdownEnum::Right);
					FDropdown(Vars::Aimbot::General::Target, FDropdownEnum::Left);
					FDropdown(Vars::Aimbot::General::Ignore, FDropdownEnum::Right);
					FSlider(Vars::Aimbot::General::AimFOV);
					FSlider(Vars::Aimbot::General::MaxTargets, FSliderEnum::Left);
					PushTransparent(!(Vars::Aimbot::General::Ignore.Value & Vars::Aimbot::General::IgnoreEnum::Invisible));
					{
						FSlider(Vars::Aimbot::General::IgnoreInvisible, FSliderEnum::Right);
					}
					PopTransparent();
					FSlider(Vars::Aimbot::General::AssistStrength, FSliderEnum::Left);
					PushTransparent(!(Vars::Aimbot::General::Ignore.Value & Vars::Aimbot::General::IgnoreEnum::Unsimulated));
					{
						FSlider(Vars::Aimbot::General::TickTolerance, FSliderEnum::Right);
					}
					PopTransparent();
					FColorPicker(Vars::Colors::FOVCircle);
					FToggle(Vars::Aimbot::General::AutoShoot, FToggleEnum::Left);
					FToggle(Vars::Aimbot::General::FOVCircle, FToggleEnum::Right);
					FToggle(Vars::Aimbot::General::LeadAndRestrict, FToggleEnum::Left);
					FToggle(Vars::Aimbot::General::NoSpread, FToggleEnum::Right);
					FToggle(Vars::Aimbot::General::NoPillRotation, FToggleEnum::Left);
				} EndSection();
				if (Vars::Debug::Options.Value)
				{
					if (Section("##Debug Aimbot"))
					{
						FText("Debug", { 5, 5 });
						if (FPopupButton("Debug", { 0, -5 }, -8))
						{
							FDropdown(Vars::Aimbot::General::AimHoldsFire);
							FDropdown(Vars::Aimbot::General::PillSpinPriority);
							FSlider(Vars::Aimbot::General::NoSpreadOffset);
							FSlider(Vars::Aimbot::General::NoSpreadAverage);
							FSlider(Vars::Aimbot::General::NoSpreadInterval);
							FSlider(Vars::Aimbot::General::NoSpreadBackupInterval);

							EndPopup();
						}
					} EndSection();
				}
				if (Section("Backtrack", 8))
				{
					FSlider(Vars::Backtrack::Latency);
					FSlider(Vars::Backtrack::Interp);
					FSlider(Vars::Backtrack::Window);
				} EndSection();
				if (Section("Crit Hack", 8))
				{
					FKeybind(Vars::CritHack::ForceCrits, FKeybindEnum::Left);
					FToggle(Vars::CritHack::AvoidRandomCrits, FToggleEnum::Right);
					FToggle(Vars::CritHack::AlwaysMeleeCrit, FToggleEnum::Left);
					FToggle(Vars::CritHack::CritEffects, FToggleEnum::Right);
				} EndSection();
				if (Vars::Debug::Options.Value)
				{
					if (Section("##Debug Backtrack"))
					{
						FText("Debug", { 5, 5 });
						if (FPopupButton("Debug", { 0, -5 }))
						{
							FSlider(Vars::Backtrack::Offset);

							EndPopup();
						}
					} EndSection();
				}
				if (Section("Healing"))
				{
					FDropdown(Vars::Aimbot::Healing::HealPriority, FDropdownEnum::Left);
					FDropdown(Vars::Aimbot::Healing::DangerIgnore, FDropdownEnum::Right);
					FToggle(Vars::Aimbot::Healing::AutoHeal, FToggleEnum::Left);
					FToggle(Vars::Aimbot::Healing::AutoArrow, FToggleEnum::Right);
					FToggle(Vars::Aimbot::Healing::AutoRepair, FToggleEnum::Left);
					FToggle(Vars::Aimbot::Healing::AutoSandvich, FToggleEnum::Right);
					FToggle(Vars::Aimbot::Healing::AutoVaccinator, FToggleEnum::Left);
					FToggle(Vars::Aimbot::Healing::ActivateOnVoice, FToggleEnum::Right);
				} EndSection();
				if (Vars::Debug::Options.Value)
				{
					if (Section("##Debug Healing"))
					{
						FText("Debug", { 5, 5 });
						if (FPopupButton("Debug", { 0, -5 }))
						{
							FSlider(Vars::Aimbot::Healing::AutoVaccinatorBulletScale);
							FSlider(Vars::Aimbot::Healing::AutoVaccinatorBlastScale);
							FSlider(Vars::Aimbot::Healing::AutoVaccinatorFireScale);
							FToggle(Vars::Aimbot::Healing::AutoVaccinatorFlamethrowerDamageOnly);

							EndPopup();
						}
					} EndSection();
				}
			}
			TableNextColumn();
			{
				if (Section("Hitscan"))
				{
					FDropdown(Vars::Aimbot::Hitscan::Hitboxes, FDropdownEnum::Left);
					FDropdown(Vars::Aimbot::Hitscan::MultipointHitboxes, FDropdownEnum::Right);
					FDropdown(Vars::Aimbot::Hitscan::Modifiers);
					FSlider(Vars::Aimbot::Hitscan::MultipointScale);
					PushTransparent(!(Vars::Aimbot::Hitscan::Modifiers.Value & Vars::Aimbot::Hitscan::ModifiersEnum::Tapfire));
					{
						FSlider(Vars::Aimbot::Hitscan::TapfireDistance);
					}
					PopTransparent();
				} EndSection();
				if (Vars::Debug::Options.Value)
				{
					if (Section("##Debug Hitscan"))
					{
						FText("Debug", { 5, 5 });
						if (FPopupButton("Debug", { 0, -5 }, -8))
						{
							FDropdown(Vars::Aimbot::Hitscan::PeekCheck, FDropdownEnum::None, 0, &Hovered); FTooltip("This should stay as doubletap only or off if you want to be able to target hitboxes other than the highest priority one", Hovered);
							FSlider(Vars::Aimbot::Hitscan::PeekAmount);
							FSlider(Vars::Aimbot::Hitscan::BoneSizeSubtract);
							FSlider(Vars::Aimbot::Hitscan::BoneSizeMinimumScale);

							EndPopup();
						}
					} EndSection();
				}
				if (Section("Projectile"))
				{
					FDropdown(Vars::Aimbot::Projectile::StrafePrediction, FDropdownEnum::Left);
					FDropdown(Vars::Aimbot::Projectile::Hitboxes, FDropdownEnum::Right);
					FDropdown(Vars::Aimbot::Projectile::SplashPrediction, FDropdownEnum::Left);
					FDropdown(Vars::Aimbot::Projectile::SplashMode, FDropdownEnum::Right);
					FDropdown(Vars::Aimbot::Projectile::AutoDetonate, FDropdownEnum::Left);
					FDropdown(Vars::Aimbot::Projectile::AutoAirblast, FDropdownEnum::Right);
					FDropdown(Vars::Aimbot::Projectile::Modifiers);
					FSlider(Vars::Aimbot::Projectile::MaxSimulationTime, FSliderEnum::Left);
					PushTransparent(!Vars::Aimbot::Projectile::StrafePrediction.Value);
					{
						FSlider(Vars::Aimbot::Projectile::HitChance, FSliderEnum::Right);
					}
					PopTransparent();
					FSlider(Vars::Aimbot::Projectile::AutodetRadius, FSliderEnum::Left);
					FSlider(Vars::Aimbot::Projectile::SplashRadius, FSliderEnum::Right);
					PushTransparent(!Vars::Aimbot::Projectile::AutoRelease.Value);
					{
						FSlider(Vars::Aimbot::Projectile::AutoRelease);
					}
					PopTransparent();
				} EndSection();
				if (Vars::Debug::Options.Value)
				{
					if (Section("##Debug Projectile"))
					{
						FText("General", { 5, 5 });
						if (FPopupButton("General", { 0, -5 }))
						{
							FSlider(Vars::Aimbot::Projectile::VelocityAverageCount, FSliderEnum::Left);
							FSlider(Vars::Aimbot::Projectile::VerticalShift, FSliderEnum::Right);
							FSlider(Vars::Aimbot::Projectile::DragOverride, FSliderEnum::Left);
							FSlider(Vars::Aimbot::Projectile::TimeOverride, FSliderEnum::Right);
							FToggle(Vars::Aimbot::Projectile::LobAnglesUnderpredict);

							Divider();
							FSlider(Vars::Aimbot::Projectile::HuntsmanLerp, FSliderEnum::Left);
							FSlider(Vars::Aimbot::Projectile::HuntsmanLerpLow, FSliderEnum::Right);
							FSlider(Vars::Aimbot::Projectile::HuntsmanAdd, FSliderEnum::Left);
							FSlider(Vars::Aimbot::Projectile::HuntsmanAddLow, FSliderEnum::Right);
							FSlider(Vars::Aimbot::Projectile::HuntsmanClamp, FSliderEnum::Left);
							FToggle(Vars::Aimbot::Projectile::HuntsmanPullPoint, FSliderEnum::Left);
							FToggle(Vars::Aimbot::Projectile::HuntsmanPullNoZ, FToggleEnum::Right);

							EndPopup();
						}

						FText("Splash", { 5, 5 });
						if (FPopupButton("Splash", { 0, -5 }))
						{
							PushTransparent(Vars::Aimbot::Projectile::SplashMode.Value != Vars::Aimbot::Projectile::SplashModeEnum::Trace);
							{
								FSlider(Vars::Aimbot::Projectile::SplashPointsDirect, FSliderEnum::Left);
								FSlider(Vars::Aimbot::Projectile::SplashPointsArc, FSliderEnum::Right);
								FSlider(Vars::Aimbot::Projectile::SplashRotateX, FSliderEnum::Left, Vars::Aimbot::Projectile::SplashRotateX[DEFAULT_BIND] < 0.f ? "random" : "%g");
								FSlider(Vars::Aimbot::Projectile::SplashRotateY, FSliderEnum::Right, Vars::Aimbot::Projectile::SplashRotateY[DEFAULT_BIND] < 0.f ? "random" : "%g");
							}
							PopTransparent();
							PushTransparent(Vars::Aimbot::Projectile::SplashMode.Value != Vars::Aimbot::Projectile::SplashModeEnum::Face);
							{
								FSlider(Vars::Aimbot::Projectile::SplashDensityDirect, FSliderEnum::Left);
								FSlider(Vars::Aimbot::Projectile::SplashDensityArc, FSliderEnum::Right);
								FSlider(Vars::Aimbot::Projectile::SplashSamplesCutoff);
							}
							PopTransparent();
							FSlider(Vars::Aimbot::Projectile::SplashAirCount, FSliderEnum::None, !Vars::Aimbot::Projectile::SplashAirCount[DEFAULT_BIND] ? "random" : "%i");

							Divider();
							FSlider(Vars::Aimbot::Projectile::SplashRestrictDirect);
							FSlider(Vars::Aimbot::Projectile::SplashRestrictArc);
							FSlider(Vars::Aimbot::Projectile::SplashRestrictFirst);

							Divider();
							FSlider(Vars::Aimbot::Projectile::DirectTraceInterval);
							FSlider(Vars::Aimbot::Projectile::SplashTraceInterval);
							FSlider(Vars::Aimbot::Projectile::LobTraceInterval);
							FToggle(Vars::Aimbot::Projectile::IntervalRetest);

							EndPopup();
						}

						FText("Ground", { 5, 5 });
						if (FPopupButton("Ground", { 0, -5 }))
						{
							FSlider(Vars::Aimbot::Projectile::GroundSamples, FSliderEnum::Left);
							FSlider(Vars::Aimbot::Projectile::GroundStraightFuzzyValue, FSliderEnum::Right);
							FSlider(Vars::Aimbot::Projectile::GroundLowMinimumSamples, FSliderEnum::Left);
							FSlider(Vars::Aimbot::Projectile::GroundHighMinimumSamples, FSliderEnum::Right);
							FSlider(Vars::Aimbot::Projectile::GroundLowMinimumDistance, FSliderEnum::Left);
							FSlider(Vars::Aimbot::Projectile::GroundHighMinimumDistance, FSliderEnum::Right);
							FSlider(Vars::Aimbot::Projectile::GroundMaxChanges, FSliderEnum::Left);
							FSlider(Vars::Aimbot::Projectile::GroundMaxChangeTime, FSliderEnum::Right);

							EndPopup();
						}

						FText("Air", { 5, 5 });
						if (FPopupButton("Air", { 0, -5 }))
						{
							FSlider(Vars::Aimbot::Projectile::AirSamples, FSliderEnum::Left);
							FSlider(Vars::Aimbot::Projectile::AirStraightFuzzyValue, FSliderEnum::Right);
							FSlider(Vars::Aimbot::Projectile::AirLowMinimumSamples, FSliderEnum::Left);
							FSlider(Vars::Aimbot::Projectile::AirHighMinimumSamples, FSliderEnum::Right);
							FSlider(Vars::Aimbot::Projectile::AirLowMinimumDistance, FSliderEnum::Left);
							FSlider(Vars::Aimbot::Projectile::AirHighMinimumDistance, FSliderEnum::Right);
							FSlider(Vars::Aimbot::Projectile::AirMaxChanges, FSliderEnum::Left);
							FSlider(Vars::Aimbot::Projectile::AirMaxChangeTime, FSliderEnum::Right);

							EndPopup();
						}

						FText("Misc", { 5, 5 });
						if (FPopupButton("Misc", { 0, -5 }))
						{
							FSlider(Vars::Aimbot::Projectile::DeltaCount, FSliderEnum::Left);
							FDropdown(Vars::Aimbot::Projectile::DeltaMode, FDropdownEnum::Right);
							FDropdown(Vars::Aimbot::Projectile::MovesimFrictionFlags);

							EndPopup();
						}
					} EndSection();
				}
				if (Section("Melee", 8))
				{
					FToggle(Vars::Aimbot::Melee::AutoBackstab, FToggleEnum::Left);
					FToggle(Vars::Aimbot::Melee::IgnoreRazorback, FToggleEnum::Right);
					FToggle(Vars::Aimbot::Melee::SwingPrediction, FToggleEnum::Left);
					FToggle(Vars::Aimbot::Melee::WhipTeam, FToggleEnum::Right);
				} EndSection();
				if (Vars::Debug::Options.Value)
				{
					if (Section("##Debug Melee"))
					{
						FText("Debug", { 5, 5 });
						if (FPopupButton("Debug", { 0, -5 }))
						{
							FSlider(Vars::Aimbot::Melee::SwingTicks, FSliderEnum::Left);
							FToggle(Vars::Aimbot::Melee::SwingPredictLag, FToggleEnum::Right);
							FDropdown(Vars::Aimbot::Melee::SwingValidateMode, FDropdownEnum::Left);
							FDropdown(Vars::Aimbot::Melee::BackstabFlags, FDropdownEnum::Right);

							EndPopup();
						}
					} EndSection();
				}
			}
			EndTable();
		}
		break;
	}
	case 1:
	{
		if (BeginTable("DrawTable", 2))
		{
			TableNextColumn();
			{
				if (Section("Line", 8))
				{
					FColorPicker(Vars::Colors::LineIgnoreZ, FColorPickerEnum::None, { 0, H::Draw.Scale(6) }, { H::Draw.Scale(12), H::Draw.Scale(6) });
					FColorPicker(Vars::Colors::Line, FColorPickerEnum::None, {}, { H::Draw.Scale(12), H::Draw.Scale(6) });
					FToggle(Vars::Visuals::Line::TracersEnabled);
					FSlider(Vars::Visuals::Line::DrawDuration);
				} EndSection();
				if (Section("Hitbox"))
				{
					FDropdown(Vars::Visuals::Hitbox::BonesEnabled, FDropdownEnum::None, -20);
					FColorPicker(Vars::Colors::TargetHitboxEdgeIgnoreZ, FColorPickerEnum::SameLine, { 0, H::Draw.Scale(30) }, { H::Draw.Scale(10), H::Draw.Scale(10) });
					FColorPicker(Vars::Colors::TargetHitboxEdge, FColorPickerEnum::SameLine, { H::Draw.Scale(-10), H::Draw.Scale(-10) }, { H::Draw.Scale(10), H::Draw.Scale(10) });
					FColorPicker(Vars::Colors::BoneHitboxEdgeIgnoreZ, FColorPickerEnum::SameLine, { H::Draw.Scale(-10), H::Draw.Scale(-10) }, { H::Draw.Scale(10), H::Draw.Scale(10) });
					FColorPicker(Vars::Colors::BoneHitboxEdge, FColorPickerEnum::SameLine, { H::Draw.Scale(-10), H::Draw.Scale(-10) }, { H::Draw.Scale(10), H::Draw.Scale(10) });
					FColorPicker(Vars::Colors::TargetHitboxFaceIgnoreZ, FColorPickerEnum::SameLine, { 0, H::Draw.Scale(30) }, { H::Draw.Scale(10), H::Draw.Scale(10) });
					FColorPicker(Vars::Colors::TargetHitboxFace, FColorPickerEnum::SameLine, { H::Draw.Scale(-10), H::Draw.Scale(-10) }, { H::Draw.Scale(10), H::Draw.Scale(10) });
					FColorPicker(Vars::Colors::BoneHitboxFaceIgnoreZ, FColorPickerEnum::SameLine, { H::Draw.Scale(-10), H::Draw.Scale(-10) }, { H::Draw.Scale(10), H::Draw.Scale(10) });
					FColorPicker(Vars::Colors::BoneHitboxFace, FColorPickerEnum::SameLine, { H::Draw.Scale(-10), H::Draw.Scale(-10) }, { H::Draw.Scale(10), H::Draw.Scale(10) });
					SameLine(); DebugDummy({ 2, H::Draw.Scale(48) });

					FDropdown(Vars::Visuals::Hitbox::BoundsEnabled, FDropdownEnum::None, -20);
					FColorPicker(Vars::Colors::BoundHitboxEdgeIgnoreZ, FColorPickerEnum::SameLine, { 0, H::Draw.Scale(20) }, { H::Draw.Scale(10), H::Draw.Scale(20) });
					FColorPicker(Vars::Colors::BoundHitboxEdge, FColorPickerEnum::SameLine, { H::Draw.Scale(-10), H::Draw.Scale(-20) }, { H::Draw.Scale(10), H::Draw.Scale(20) });
					FColorPicker(Vars::Colors::BoundHitboxFaceIgnoreZ, FColorPickerEnum::SameLine, { 0, H::Draw.Scale(20) }, {H::Draw.Scale(10), H::Draw.Scale(20)});
					FColorPicker(Vars::Colors::BoundHitboxFace, FColorPickerEnum::SameLine, { H::Draw.Scale(-10), H::Draw.Scale(-20) }, { H::Draw.Scale(10), H::Draw.Scale(20) });
					SameLine(); DebugDummy({ 0, H::Draw.Scale(48) });

					FSlider(Vars::Visuals::Hitbox::DrawDuration);
				} EndSection();
			}
			TableNextColumn();
			{
				if (Section("Prediction"))
				{
					FDropdown(Vars::Visuals::Prediction::PlayerPath, FDropdownEnum::Left, -10);
					FColorPicker(Vars::Colors::PlayerPathIgnoreZ, FColorPickerEnum::SameLine, { 0, H::Draw.Scale(20) }, { H::Draw.Scale(10), H::Draw.Scale(20) });
					FColorPicker(Vars::Colors::PlayerPath, FColorPickerEnum::SameLine, { H::Draw.Scale(-10), H::Draw.Scale(-20) }, { H::Draw.Scale(10), H::Draw.Scale(20) });
					SameLine(); DebugDummy({ 0, H::Draw.Scale(48) });
					FDropdown(Vars::Visuals::Prediction::ProjectilePath, FDropdownEnum::Right, -10);
					FColorPicker(Vars::Colors::ProjectilePathIgnoreZ, FColorPickerEnum::SameLine, { 0, H::Draw.Scale(20) }, { H::Draw.Scale(10), H::Draw.Scale(20) });
					FColorPicker(Vars::Colors::ProjectilePath, FColorPickerEnum::SameLine, { H::Draw.Scale(-10), H::Draw.Scale(-20) }, { H::Draw.Scale(10), H::Draw.Scale(20) });
					SameLine(); DebugDummy({ 0, H::Draw.Scale(48) });
					FToggle(Vars::Visuals::Prediction::SwingLines);
					FSlider(Vars::Visuals::Prediction::PlayerDrawDuration, FSliderEnum::Left, !Vars::Visuals::Prediction::PlayerDrawDuration[DEFAULT_BIND] ? "timed" : "%g");
					FSlider(Vars::Visuals::Prediction::ProjectileDrawDuration, FSliderEnum::Right, !Vars::Visuals::Prediction::ProjectileDrawDuration[DEFAULT_BIND] ? "timed" : "%g");
				} EndSection();
				if (Section("Simulation"))
				{
					FDropdown(Vars::Visuals::Simulation::TrajectoryPath, FDropdownEnum::Left, -10);
					FColorPicker(Vars::Colors::TrajectoryPathIgnoreZ, FColorPickerEnum::SameLine, { 0, H::Draw.Scale(20) }, { H::Draw.Scale(10), H::Draw.Scale(20) });
					FColorPicker(Vars::Colors::TrajectoryPath, FColorPickerEnum::SameLine, { H::Draw.Scale(-10), H::Draw.Scale(-20) }, { H::Draw.Scale(10), H::Draw.Scale(20) });
					SameLine(); DebugDummy({ 0, H::Draw.Scale(48) });
					FDropdown(Vars::Visuals::Simulation::ShotPath, FDropdownEnum::Right, -10);
					FColorPicker(Vars::Colors::ShotPathIgnoreZ, FColorPickerEnum::SameLine, { 0, H::Draw.Scale(20) }, { H::Draw.Scale(10), H::Draw.Scale(20) });
					FColorPicker(Vars::Colors::ShotPath, FColorPickerEnum::SameLine, { H::Draw.Scale(-10), H::Draw.Scale(-20) }, { H::Draw.Scale(10), H::Draw.Scale(20) });
					SameLine(); DebugDummy({ 0, H::Draw.Scale(48) });
					FDropdown(Vars::Visuals::Simulation::SplashRadius, FDropdownEnum::None, -10);
					FColorPicker(Vars::Colors::SplashRadiusIgnoreZ, FColorPickerEnum::SameLine, { 0, H::Draw.Scale(20) }, { H::Draw.Scale(10), H::Draw.Scale(20) });
					FColorPicker(Vars::Colors::SplashRadius, FColorPickerEnum::SameLine, { H::Draw.Scale(-10), H::Draw.Scale(-20) }, { H::Draw.Scale(10), H::Draw.Scale(20) });
					SameLine(); DebugDummy({ 0, H::Draw.Scale(48) });
					FToggle(Vars::Visuals::Simulation::ProjectileCamera, FToggleEnum::Left);
					FToggle(Vars::Visuals::Simulation::Box, FToggleEnum::Right);
				} EndSection();
				if (Vars::Debug::Options.Value)
				{
					if (Section("##Debug"))
					{
						FText("Extra", { 5, 5 });
						if (FPopupButton("Extra", { 0, -5 }, -8))
						{
							FDropdown(Vars::Visuals::Prediction::RealPath, FDropdownEnum::None, -10);
							FColorPicker(Vars::Colors::RealPath, FColorPickerEnum::SameLine, {}, { H::Draw.Scale(10), H::Draw.Scale(20) });
							FColorPicker(Vars::Colors::RealPathIgnoreZ, FColorPickerEnum::SameLine, { H::Draw.Scale(-10), H::Draw.Scale(20) }, { H::Draw.Scale(10), H::Draw.Scale(20) });

							FSlider(Vars::Visuals::Path::SeparatorSpacing, FSliderEnum::Left);
							FSlider(Vars::Visuals::Path::SeparatorLength, FSliderEnum::Right);

							EndPopup();
						}

						FText("Simulation", { 5, 5 });
						if (FPopupButton("Simulation", { 0, -5 }))
						{
							FToggle(Vars::Visuals::Trajectory::Override);
							bool bApply = FButton("Apply current");
							FSDropdown(Vars::Visuals::Trajectory::Type);
							FSlider(Vars::Visuals::Trajectory::OffsetX);
							FSlider(Vars::Visuals::Trajectory::OffsetY);
							FSlider(Vars::Visuals::Trajectory::OffsetZ);
							FSlider(Vars::Visuals::Trajectory::ForwardRedirect);
							FSlider(Vars::Visuals::Trajectory::ForwardCutoff);
							FSlider(Vars::Visuals::Trajectory::Hull);
							FSlider(Vars::Visuals::Trajectory::Speed);
							FSlider(Vars::Visuals::Trajectory::Gravity);
							FSlider(Vars::Visuals::Trajectory::LifeTime);
							FSlider(Vars::Visuals::Trajectory::UpVelocity);
							FSlider(Vars::Visuals::Trajectory::AngularVelocityX);
							FSlider(Vars::Visuals::Trajectory::AngularVelocityY);
							FSlider(Vars::Visuals::Trajectory::AngularVelocityZ);
							FSlider(Vars::Visuals::Trajectory::Drag);
							FSlider(Vars::Visuals::Trajectory::DragX);
							FSlider(Vars::Visuals::Trajectory::DragY);
							FSlider(Vars::Visuals::Trajectory::DragZ);
							FSlider(Vars::Visuals::Trajectory::AngularDragX);
							FSlider(Vars::Visuals::Trajectory::AngularDragY);
							FSlider(Vars::Visuals::Trajectory::AngularDragZ);
							FSlider(Vars::Visuals::Trajectory::MaxVelocity);
							FSlider(Vars::Visuals::Trajectory::MaxAngularVelocity);

							if (bApply)
							{
								auto pLocal = H::Entities.GetLocal();
								auto pWeapon = H::Entities.GetWeapon();
								if (pLocal && pWeapon)
								{
									ProjectileInfo tProjInfo = {};
									bool bOriginal = Vars::Visuals::Trajectory::Override.Value;
									Vars::Visuals::Trajectory::Override.Value = false;
									bool bSetup = F::ProjSim.GetInfo(pLocal, pWeapon, {}, tProjInfo, ProjSimEnum::Interp)
											   && F::ProjSim.Initialize(tProjInfo, false);
									Vars::Visuals::Trajectory::Override.Value = bOriginal;
									if (bSetup)
									{
										Vec3 vLocalEye = pLocal->GetEyePosition();
										Vec3 vOffset = tProjInfo.m_vPos - vLocalEye; vOffset.y *= -1;
										float flForwardRedirect = 0.f, flForwardCutoff = 0.f;
										switch (tProjInfo.m_uType)
										{
										case FNV1A::Hash32Const("models/weapons/w_models/w_rocket.mdl"):
										case FNV1A::Hash32Const("models/weapons/w_models/w_drg_ball.mdl"):
										case FNV1A::Hash32Const("models/weapons/w_models/w_flaregun_shell.mdl"):
										case FNV1A::Hash32Const("models/weapons/w_models/w_arrow.mdl"):
										case FNV1A::Hash32Const("models/weapons/w_models/w_syringe_proj.mdl"):
										case FNV1A::Hash32Const("models/weapons/w_models/w_repair_claw.mdl"):
											flForwardRedirect = 2000.f, flForwardCutoff = 0.1f; break;
										case FNV1A::Hash32Const("models/weapons/c_models/c_flameball/c_flameball.mdl"):
											flForwardRedirect = H::ConVars.FindVar("tf_fireball_distance")->GetFloat(), flForwardCutoff = 1.f;
										}
										physics_performanceparams_t params = {}; F::ProjSim.m_pEnv->GetPerformanceSettings(&params);
										Vec3 vVelocity, vAngVelocity; F::ProjSim.m_pObj->GetVelocity(&vVelocity, &vAngVelocity);

										Vars::Visuals::Trajectory::OffsetX[DEFAULT_BIND] = vOffset.x;
										Vars::Visuals::Trajectory::OffsetY[DEFAULT_BIND] = vOffset.y;
										Vars::Visuals::Trajectory::OffsetZ[DEFAULT_BIND] = vOffset.z;
										Vars::Visuals::Trajectory::ForwardRedirect[DEFAULT_BIND] = flForwardRedirect;
										Vars::Visuals::Trajectory::ForwardCutoff[DEFAULT_BIND] = flForwardCutoff;
										Vars::Visuals::Trajectory::Hull[DEFAULT_BIND] = tProjInfo.m_vHull.x;
										Vars::Visuals::Trajectory::Speed[DEFAULT_BIND] = vVelocity.x;
										Vars::Visuals::Trajectory::Gravity[DEFAULT_BIND] = tProjInfo.m_flGravity;
										Vars::Visuals::Trajectory::LifeTime[DEFAULT_BIND] = tProjInfo.m_flLifetime;
										Vars::Visuals::Trajectory::UpVelocity[DEFAULT_BIND] = vVelocity.z;
										Vars::Visuals::Trajectory::AngularVelocityX[DEFAULT_BIND] = vAngVelocity.x;
										Vars::Visuals::Trajectory::AngularVelocityY[DEFAULT_BIND] = vAngVelocity.y;
										Vars::Visuals::Trajectory::AngularVelocityZ[DEFAULT_BIND] = vAngVelocity.z;
										Vars::Visuals::Trajectory::Drag[DEFAULT_BIND] = F::ProjSim.m_pObj->m_dragCoefficient;
										Vars::Visuals::Trajectory::DragX[DEFAULT_BIND] = F::ProjSim.m_pObj->m_dragBasis.x;
										Vars::Visuals::Trajectory::DragY[DEFAULT_BIND] = F::ProjSim.m_pObj->m_dragBasis.y;
										Vars::Visuals::Trajectory::DragZ[DEFAULT_BIND] = F::ProjSim.m_pObj->m_dragBasis.z;
										Vars::Visuals::Trajectory::AngularDragX[DEFAULT_BIND] = F::ProjSim.m_pObj->m_angDragBasis.x;
										Vars::Visuals::Trajectory::AngularDragY[DEFAULT_BIND] = F::ProjSim.m_pObj->m_angDragBasis.y;
										Vars::Visuals::Trajectory::AngularDragZ[DEFAULT_BIND] = F::ProjSim.m_pObj->m_angDragBasis.z;
										Vars::Visuals::Trajectory::MaxVelocity[DEFAULT_BIND] = params.maxVelocity;
										Vars::Visuals::Trajectory::MaxAngularVelocity[DEFAULT_BIND] = params.maxAngularVelocity;
									}
								}
							}

							EndPopup();
						}
					} EndSection();
				}
			}
			EndTable();
		}
		break;
	}
	}
}

void CMenu::MenuHVH(int iTab)
{
	using namespace ImGui;

	switch (iTab)
	{
	case 0:
	{
		if (BeginTable("HvHTable", 2))
		{
			TableNextColumn();
			{
				if (Section("Antiaim", 8))
				{
					FToggle(Vars::AntiAim::Enabled, FToggleEnum::Left, &Hovered); FTooltip("Fakes your view angle sent to the server (yaw/pitch) separately from what you actually see", Hovered);
					FToggle(Vars::AntiAim::MinWalk, FToggleEnum::Right, &Hovered); FTooltip("While standing still, fakes a tiny bit of movement so resolvers that rely on your real velocity see a walking state instead", Hovered);
						FToggle(Vars::AntiAim::HidePitchOnShot, FToggleEnum::Left, &Hovered); FTooltip("On a hitscan shot, briefly sends a nonsense pitch (same shot direction) so the pitch other clients see when you fire is useless", Hovered);
						FToggle(Vars::AntiAim::AntiAimLines, FToggleEnum::Right, &Hovered); FTooltip("Shows the real and sent anti-aim directions around your player", Hovered);
						FDropdown(Vars::AntiAim::Threat, FDropdownEnum::Left, 0, &Hovered); FTooltip("Only antiaim while an enemy is there or something", Hovered);
						FDropdown(Vars::Visuals::Hitbox::LocalHitboxes, FDropdownEnum::Right, -20, &Hovered); FTooltip("Shows your hitboxes", Hovered);
						 
						const ImVec2 vNextRow = GetCursorPos();
						const auto vRow = *pRowSizes;
						FColorPicker(Vars::Visuals::Hitbox::LocalHitboxRealHeadColor, FColorPickerEnum::SameLine | FColorPickerEnum::NoTooltip, { 0, H::Draw.Scale(20) }, { H::Draw.Scale(10), H::Draw.Scale(20) }, {}, &Hovered); FTooltip("Color for the real-angle head hitbox overlay.", Hovered);
						FColorPicker(Vars::Visuals::Hitbox::LocalHitboxRealBodyColor, FColorPickerEnum::SameLine | FColorPickerEnum::NoTooltip, { H::Draw.Scale(-10), H::Draw.Scale(-20) }, { H::Draw.Scale(10), H::Draw.Scale(20) }, {}, &Hovered); FTooltip("Color for the real-angle body hitbox overlay.", Hovered);
						FColorPicker(Vars::Visuals::Hitbox::LocalHitboxFakeHeadColor, FColorPickerEnum::SameLine | FColorPickerEnum::NoTooltip, { 0, H::Draw.Scale(20) }, { H::Draw.Scale(10), H::Draw.Scale(20) }, {}, &Hovered); FTooltip("Color for the sent-angle head hitbox overlay.", Hovered);
						FColorPicker(Vars::Visuals::Hitbox::LocalHitboxFakeBodyColor, FColorPickerEnum::SameLine | FColorPickerEnum::NoTooltip, { H::Draw.Scale(-10), H::Draw.Scale(-20) }, { H::Draw.Scale(10), H::Draw.Scale(20) }, {}, &Hovered); FTooltip("Color for the sent-angle body hitbox overlay.", Hovered);
						*pRowSizes = vRow;
						SetCursorPos(vNextRow); DebugDummy({});
						FDropdown(Vars::AntiAim::PitchFake, FDropdownEnum::Left, 0, &Hovered); FTooltip("Pitch Other players see", Hovered);
						FDropdown(Vars::AntiAim::PitchReal, FDropdownEnum::Right, 0, &Hovered); FTooltip("Pitch Other players see Auto uses a per-class/weapon known-good extreme pitch.", Hovered);
						FDropdown(Vars::AntiAim::YawFake, FDropdownEnum::Left, 0, &Hovered); FTooltip("Yaw Other players see", Hovered);
						FDropdown(Vars::AntiAim::YawReal, FDropdownEnum::Right, 0, &Hovered); FTooltip("Yaw Other players see Freestand builds a temporary pose for each candidate yaw at the pitch being sent, then checks visibility across sampled head, torso, arm and leg hitbox positions. It selects the least exposed candidate and falls back to Offset when there is no useful target or no meaningful cover difference.", Hovered);
						FDropdown(Vars::AntiAim::FakeYawBase, FDropdownEnum::Left, 0, &Hovered); FTooltip("What the fake offset/value is measured from.", Hovered);
						FDropdown(Vars::AntiAim::RealYawBase, FDropdownEnum::Right, 0, &Hovered); FTooltip("What the real offset/value is measured from: your view, the closest hitscan enemy, or the closest scoped sniper.", Hovered);
						FSlider(Vars::AntiAim::FakeYawOffset, FSliderEnum::Left, nullptr, &Hovered); FTooltip("Added to the fake base yaw.", Hovered);
						FSlider(Vars::AntiAim::RealYawOffset, FSliderEnum::Right, nullptr, &Hovered); FTooltip("Added to the real base yaw. 180 = facing directly away from it.", Hovered);
						PushTransparent(Vars::AntiAim::YawFake.Value != Vars::AntiAim::YawEnum::Dynamic);
						{
							FSlider(Vars::AntiAim::FakeYawValue, FSliderEnum::Left, nullptr, &Hovered); FTooltip("The second fake offset Dynamic alternates to.", Hovered);
						}
						PopTransparent();
						PushTransparent(Vars::AntiAim::YawReal.Value != Vars::AntiAim::YawEnum::Dynamic);
						{
							FSlider(Vars::AntiAim::RealYawValue, FSliderEnum::Right, nullptr, &Hovered); FTooltip("The second real offset Dynamic alternates to.", Hovered);
						}
						PopTransparent();
						PushTransparent(Vars::AntiAim::YawFake.Value != Vars::AntiAim::YawEnum::Spin && Vars::AntiAim::YawReal.Value != Vars::AntiAim::YawEnum::Spin);
						{
							FSlider(Vars::AntiAim::SpinSpeed, FSliderEnum::Left, nullptr, &Hovered); FTooltip("Degrees per tick the Spin mode rotates at.", Hovered);
						}
						PopTransparent();
						PushTransparent(Vars::AntiAim::YawFake.Value != Vars::AntiAim::YawEnum::Dynamic && Vars::AntiAim::YawReal.Value != Vars::AntiAim::YawEnum::Dynamic);
						{
							FSlider(Vars::AntiAim::DynamicRate, FSliderEnum::Right, nullptr, &Hovered); FTooltip("How often Dynamic swaps between its two offsets.", Hovered);
						}
						PopTransparent();
					SameLine(); DebugDummy({ 0, H::Draw.Scale(48) });
				} EndSection();
				if (Section("Resolver", 8))
				{
					FToggle(Vars::Resolver::Enabled, FToggleEnum::Left, &Hovered); FTooltip("Uses resolved yaw, pitch and minwalk values when building enemy backtrack records.", Hovered);
					PushTransparent(!Vars::Resolver::Enabled.Value);
					{
						FToggle(Vars::Resolver::AutoResolve, FToggleEnum::Right, &Hovered); FTooltip("After a shot gets no damage confirmation, adjusts the target's stored yaw or pitch guess.", Hovered);
						PushTransparent(Transparent || !Vars::Resolver::AutoResolve.Value);
						{
							FToggle(Vars::Resolver::AutoResolveCheatersOnly, FToggleEnum::Left, &Hovered); FTooltip("Limits automatic corrections to players marked with the Cheater tag.", Hovered);
							FToggle(Vars::Resolver::AutoResolveHeadshotOnly, FToggleEnum::Right, &Hovered); FTooltip("Only updates after a headshot-eligible shot at the head.", Hovered);
							PushTransparent(Transparent || !Vars::Resolver::AutoResolveYawAmount.Value);
							{
								FSlider(Vars::Resolver::AutoResolveYawAmount, FSliderEnum::Left, nullptr, &Hovered); FTooltip("Yaw adjustment added after an unconfirmed shot. 0 disables yaw correction.", Hovered);
							}
							PopTransparent();
							PushTransparent(Transparent || !Vars::Resolver::AutoResolvePitchAmount.Value);
							{
								FSlider(Vars::Resolver::AutoResolvePitchAmount, FSliderEnum::Right, nullptr, &Hovered); FTooltip("Pitch adjustment added after an unconfirmed shot. 0 disables pitch correction.", Hovered);
							}
							PopTransparent();
						}
						PopTransparent();
						FSlider(Vars::Resolver::CycleYaw, FSliderEnum::Left, nullptr, &Hovered); FTooltip("Degrees added to the closest-to-crosshair target's yaw guess every 0.5 seconds; 0 disables cycling.", Hovered);
						FSlider(Vars::Resolver::CyclePitch, FSliderEnum::Right, nullptr, &Hovered); FTooltip("Degrees added to the closest target's out-of-bounds pitch guess every 0.5 seconds; sniper dots override it.", Hovered);
						FToggle(Vars::Resolver::CycleView, FToggleEnum::Left, &Hovered); FTooltip("Alternates the yaw reference between the target's sent angle and the direction toward you.", Hovered);
						FToggle(Vars::Resolver::CycleMinwalk, FToggleEnum::Right, &Hovered); FTooltip("Alternates whether the target is treated as minwalking.", Hovered);
					}
					PopTransparent();
				} EndSection();
			}
			TableNextColumn();
			{
				if (Section("Doubletap", 8))
				{
					FToggle(Vars::Doubletap::Doubletap, FToggleEnum::Left, &Hovered); FTooltip("Uses stored ticks to send an eligible attack with multiple command ticks.", Hovered);
					FToggle(Vars::Doubletap::Warp, FToggleEnum::Right, &Hovered); FTooltip("Uses stored ticks to advance commands in a burst, attacks force a packet send.", Hovered);
					FToggle(Vars::Doubletap::RechargeTicks, FToggleEnum::Left, &Hovered); FTooltip("Rebuilds stored ticks automatically whenever recharge is available.", Hovered);
					FToggle(Vars::Doubletap::AntiWarp, FToggleEnum::Right, &Hovered); FTooltip("Counters movement during a shifted attack to keep its starting position more consistent.", Hovered);
					FSlider(Vars::Doubletap::TickLimit, FSliderEnum::Left, nullptr, &Hovered); FTooltip("Stored ticks required before Doubletap can trigger, also sets its shift size.", Hovered);
					FSlider(Vars::Doubletap::WarpRate, FSliderEnum::Right, nullptr, &Hovered); FTooltip("How many stored ticks Warp spends per activation.", Hovered);
					FSlider(Vars::Doubletap::RechargeLimit, FSliderEnum::Left, nullptr, &Hovered); FTooltip("Maximum number of shifted ticks kept available for use.", Hovered);
					FSlider(Vars::Doubletap::PassiveRecharge, FSliderEnum::Right, nullptr, &Hovered); FTooltip("Passive recharge rate in ticks per second. 0 disables it; it works without Recharge ticks.", Hovered);
				} EndSection();
				if (Section("Fakelag"))
				{
					FDropdown(Vars::Fakelag::Fakelag, FDropdownEnum::Left, 0, &Hovered); FTooltip("Off sends normally; Plain holds a fixed count; Random samples a range; Adaptive scales with movement.", Hovered);
					FDropdown(Vars::Fakelag::Options, FDropdownEnum::Right, 0, &Hovered); FTooltip("Only moving needs input, On unduck chokes the stand-up transition, Not airborne skips air, Anti backtrack waits out old records, Peek checks predicted visibility, Desync batches animation changes.", Hovered);
					PushTransparent(Vars::Fakelag::Fakelag.Value != Vars::Fakelag::FakelagEnum::Plain && Vars::Fakelag::Fakelag.Value != Vars::Fakelag::FakelagEnum::Adaptive);
					{
						FSlider(Vars::Fakelag::PlainTicks, FSliderEnum::Left, nullptr, &Hovered); FTooltip("Maximum commands held in Plain mode, server limits can reduce the actual count.", Hovered);
					}
					PopTransparent();
					PushTransparent(Vars::Fakelag::Fakelag.Value != Vars::Fakelag::FakelagEnum::Random);
					{
						FSlider(Vars::Fakelag::RandomTicks, FSliderEnum::Right, nullptr, &Hovered); FTooltip("Lower and upper bounds sampled for each Random cycle.", Hovered);
					}
					PopTransparent();
					FDropdown(Vars::Fakelag::Threat, FDropdownEnum::None, 0, &Hovered); FTooltip("Waits for a headshot threat, visible enemy, or tagged cheater, the selected mode decides which qualifies", Hovered);
					FToggle(Vars::Fakelag::UnchokeOnAttack, FToggleEnum::Left, &Hovered); FTooltip("Sends a packet when you attack instead of delaying it with fakelag", Hovered);
					FToggle(Vars::Fakelag::RetainBlastJump, FToggleEnum::Right, &Hovered); FTooltip("Keeps the blastjump landing transition choked instead of sending it immediately", Hovered);
				} EndSection();
				if (Vars::Debug::Options.Value)
				{
					if (Section("##Debug Fakelag"))
					{
						FText("Debug", { 5, 5 });
						if (FPopupButton("Debug", { 0, -5 }))
						{
							FToggle(Vars::Fakelag::RetainSoldierOnly, FToggleEnum::None, &Hovered); FTooltip("Limits blastjump retention to Soldier.", Hovered);

							EndPopup();
						}
					} EndSection();
				}
				if (Section("Auto Peek", 8))
				{
					FKeybind(Vars::AutoPeek::Enabled, FKeybindEnum::None, &Hovered); FTooltip("Walks you back on-shot", Hovered);
				} EndSection();
				if (Section("Speedhack", 8))
				{
					PushTransparent(Vars::Speedhack::Scale.Value == 1);
					{
						FSlider(Vars::Speedhack::Scale, FSliderEnum::None, nullptr, &Hovered); FTooltip("Command ticks processed per engine move. 1 leaves normal timing unchanged", Hovered);
					}
					PopTransparent();
				} EndSection();
			}
			EndTable();
		}
		break;
	}
	}
}

void CMenu::MenuVisuals(int iTab)
{
	using namespace ImGui;

	switch (iTab)
	{
	case 0:
	{

		if (!F::Groups.m_vGroups.empty()
			&& BeginTable("VisualsESPTable", 2))
		{
			m_iCurrentGroup = std::min(m_iCurrentGroup, F::Groups.m_vGroups.size() - 1);
			auto& tGroup = F::Groups.m_vGroups[m_iCurrentGroup];

			TableNextColumn();
			{
				if (Section("Color", 8))
				{
					FColorPicker("Group color", &tGroup.m_tColor, FColorPickerEnum::Left);
					FToggle("Tags override color", &tGroup.m_bTagsOverrideColor, FToggleEnum::Right);
				} EndSection();
				if (Section("Targets"))
				{
					FDropdown("Targets", &tGroup.m_iTargets, { "Players", "Buildings", "Projectiles", "Ragdolls", "Objective", "NPCs", "Health", "Ammo", "Money", "Powerups", "Spellbook", "Bombs", "Gargoyle", "##Divider", "Fake angle", "Viewmodel weapon", "Viewmodel hands" }, {}, FDropdownEnum::Multi);
				} EndSection();
				if (Section("Conditions"))
				{
					FDropdown("Conditions", &tGroup.m_iConditions, { "Enemy", "Team", "BLU", "RED", "##Divider", "Local", "Friends", "Party", "Priority", "Target", "##Divider", "Dormant" }, {}, FDropdownEnum::Multi);
					Divider(H::Draw.Scale(8), H::Draw.Scale(-1));
					PushTransparent(!(tGroup.m_iTargets & TargetsEnum::Players));
					{
						FDropdown("Players", &tGroup.m_iPlayers, { "Scout", "Soldier", "Pyro", "Demoman", "Heavy", "Engineer", "Medic", "Sniper", "Spy", "##Divider", "Invulnerable", "Crits", "Invisible", "Disguise", "Hurt" }, {}, FDropdownEnum::Multi, 0, "All");
					}
					PopTransparent();
					PushTransparent(!(tGroup.m_iTargets & TargetsEnum::Buildings));
					{
						FDropdown("Buildings", &tGroup.m_iBuildings, { "Sentry", "Dispenser", "Teleporter", "##Divider", "Hurt" }, {}, FDropdownEnum::Multi, 0, "All");
					}
					PopTransparent();
					PushTransparent(!(tGroup.m_iTargets & TargetsEnum::Projectiles));
					{
						FDropdown("Projectiles", &tGroup.m_iProjectiles, { "Rocket", "Sticky", "Pipe", "Arrow", "Heal", "Flare", "Fire", "Repair", "Cleaver", "Milk", "Jarate", "Gas", "Bauble", "Baseball", "Energy", "Short circuit", "Meteor shower", "Lightning", "Fireball", "Bomb", "Bats", "Pumpkin", "Monoculus", "Skeleton", "Misc", "##Divider", "Crit", "Minicrit" }, {}, FDropdownEnum::Multi, 0, "All");
					}
					PopTransparent();
				} EndSection();
			}
			TableNextColumn();
			{
				if (Section("ESP"))
				{
					std::vector<const char*> vEntries = { "Name", "Box", "Distance" };
					std::vector<int> vValues = { ESPEnum::Name, ESPEnum::Box, ESPEnum::Distance };
					if (tGroup.m_iTargets & TargetsEnum::Players)
					{
						vEntries.insert(vEntries.end(), { "Bones" });
						vValues.insert(vValues.end(), { ESPEnum::Bones });
					}
					if (tGroup.m_iTargets & (TargetsEnum::Players | TargetsEnum::Buildings))
					{
						vEntries.insert(vEntries.end(), { "Health bar", "Health text" });
						vValues.insert(vValues.end(), { ESPEnum::HealthBar, ESPEnum::HealthText });
					}
					if (tGroup.m_iTargets & TargetsEnum::Players)
					{
						vEntries.insert(vEntries.end(), { "Uber bar", "Uber text", "Class icon", "Class text", "Weapon icon", "Weapon text", "Priority", "Labels", "Buffs", "Debuffs" });
						vValues.insert(vValues.end(), { ESPEnum::UberBar, ESPEnum::UberText, ESPEnum::ClassIcon, ESPEnum::ClassText, ESPEnum::WeaponIcon, ESPEnum::WeaponText, ESPEnum::Priority, ESPEnum::Labels, ESPEnum::Buffs, ESPEnum::Debuffs });
					}
					if (tGroup.m_iTargets & (TargetsEnum::Players | TargetsEnum::Buildings | TargetsEnum::Projectiles | TargetsEnum::Objective))
					{
						vEntries.insert(vEntries.end(), { "Flags" });
						vValues.insert(vValues.end(), { ESPEnum::Flags });
					}
					if (tGroup.m_iTargets & TargetsEnum::Players)
					{
						vEntries.insert(vEntries.end(), { "Lag compensation", "Ping", "KDR" });
						vValues.insert(vValues.end(), { ESPEnum::LagCompensation, ESPEnum::Ping, ESPEnum::KDR });
					}
					if (tGroup.m_iTargets & (TargetsEnum::Buildings | TargetsEnum::Projectiles))
					{
						vEntries.insert(vEntries.end(), { "Owner" });
						vValues.insert(vValues.end(), { ESPEnum::Owner });
					}
					if (tGroup.m_iTargets & TargetsEnum::Buildings)
					{
						vEntries.insert(vEntries.end(), { "Level", "Ammo bars", "Ammo text" });
						vValues.insert(vValues.end(), { ESPEnum::Level, ESPEnum::AmmoBars, ESPEnum::AmmoText });
					}
					if (tGroup.m_iTargets & TargetsEnum::Objective)
					{
						vEntries.insert(vEntries.end(), { "Intel return time" });
						vValues.insert(vValues.end(), { ESPEnum::IntelReturnTime });
					}

					PushTransparent(tGroup.m_iTargets && !(tGroup.m_iTargets & TargetsEnum::ESP));
					{
						FDropdown("Draw", &tGroup.m_iESP, vEntries, vValues, FDropdownEnum::Multi);
					}
					PopTransparent();
				} EndSection();
				if (Section("Chams"))
				{
					if (!tGroup.m_iTargets || tGroup.m_iTargets & TargetsEnum::Occluded)
					{
						FMDropdown("Visible material", &tGroup.m_tChams.Visible, FDropdownEnum::Left);
						FMDropdown("Occluded material", &tGroup.m_tChams.Occluded, FDropdownEnum::Right);
					}
					else
						FMDropdown("Material", &tGroup.m_tChams.Visible);
				} EndSection();
				if (Section("Glow", 8))
				{
					PushTransparent(!tGroup.m_tGlow.Stencil);
					{
						FSlider("Stencil scale", &tGroup.m_tGlow.Stencil, 0, 10, 1, "%i", FSliderEnum::Left | FSliderEnum::Min);
					}
					PopTransparent();
					PushTransparent(!tGroup.m_tGlow.Blur);
					{
						FSlider("Blur scale", &tGroup.m_tGlow.Blur, 0.f, 10.f, 1.f, "%g", FSliderEnum::Right | FSliderEnum::Min | FSliderEnum::Precision);
					}
					PopTransparent();
				} EndSection();
				if (Section("Misc", 8))
				{
					FToggle("Offscreen arrows", &tGroup.m_bOffscreenArrows, FToggleEnum::Left);
					if (FPopupButton("OffscreenArrows"))
					{
						FSlider("Arc length", &tGroup.m_iOffscreenArrowsArcLength, 1, 90, 1, "%i°", FSliderEnum::Precision);
						FSlider("Thickness", &tGroup.m_iOffscreenArrowsThickness, 1, 20, 1, "%i px", FSliderEnum::Precision);
						FSlider("Center distance", &tGroup.m_iOffscreenArrowsCenterDistance, 0, 1000, 25, "%i", FSliderEnum::Precision);
						FSlider("Max distance", &tGroup.m_flOffscreenArrowsMaxDistance, 0.f, 5000.f, 50.f, "%g", FSliderEnum::Min | FSliderEnum::Precision);

						EndPopup();
					}

					FToggle("Pickup timer", &tGroup.m_bPickupTimer);

					FToggle("Backtrack", &tGroup.m_iBacktrack, BacktrackEnum::Enabled, FToggleEnum::Left);
					if (FPopupButton("Backtrack", {}, -8))
					{
						FDropdown("##Draw", &tGroup.m_iBacktrack, { "Last", "First", "##Divider", "Always" }, { BacktrackEnum::Last, BacktrackEnum::First, BacktrackEnum::Always }, FDropdownEnum::Multi | FDropdownEnum::NoSanitization, 0, "All");

						FMDropdown("Visible material", &tGroup.m_tBacktrackChams.Visible, FDropdownEnum::Left);
						FMDropdown("Occluded material", &tGroup.m_tBacktrackChams.Occluded, FDropdownEnum::Right);

						SetCursorPosY(GetCursorPosY() + H::Draw.Scale(8));
						PushTransparent(!tGroup.m_tBacktrackGlow.Stencil);
						{
							FSlider("Stencil scale## Backtrack", &tGroup.m_tBacktrackGlow.Stencil, 0, 10, 1, "%i", FSliderEnum::Left | FSliderEnum::Min);
						}
						PopTransparent();
						PushTransparent(!tGroup.m_tBacktrackGlow.Blur);
						{
							FSlider("Blur scale## Backtrack", &tGroup.m_tBacktrackGlow.Blur, 0.f, 10.f, 1.f, "%g", FSliderEnum::Right | FSliderEnum::Min | FSliderEnum::Precision);
						}
						PopTransparent();

						EndPopup();
					}

					FToggle("Trajectory", &tGroup.m_iTrajectory, TrajectoryEnum::Enabled, FToggleEnum::Left);
					if (FPopupButton("Trajectory", {}, -8))
					{
						FDropdown("Flags", &tGroup.m_iTrajectory, { "Predict", "##Divider", "Radius", "Trace", "Sphere", "##Divider", "Path" }, { TrajectoryEnum::Predict, TrajectoryEnum::Radius, TrajectoryEnum::Trace, TrajectoryEnum::Sphere, TrajectoryEnum::Path }, FDropdownEnum::Multi | FDropdownEnum::NoSanitization);
						FToggle("Ignore Z", &tGroup.m_iTrajectory, SightlinesEnum::IgnoreZ);

						EndPopup();
					}

					FToggle("Sightlines", &tGroup.m_iSightlines, SightlinesEnum::Enabled, FToggleEnum::Left);
					if (FPopupButton("Sightlines"))
					{
						FToggle("Ignore Z", &tGroup.m_iSightlines, SightlinesEnum::IgnoreZ);

						EndPopup();
					}
				} EndSection();
			}
			EndTable();
		}
		break;
	}
	case 1:
	{
		if (BeginTable("VisualsMiscTable", 2))
		{
			TableNextColumn();
			{
				if (Section("UI"))
				{
					FDropdown(Vars::Visuals::UI::StreamerMode, FDropdownEnum::Left);
					FDropdown(Vars::Visuals::UI::ChatTags, FDropdownEnum::Right, -10);
					FColorPicker(Vars::Colors::Local, FColorPickerEnum::SameLine, {}, { H::Draw.Scale(10), H::Draw.Scale(40) });
					PushTransparent(!Vars::Visuals::UI::FieldOfView.Value);
					{
						FSlider(Vars::Visuals::UI::FieldOfView);
					}
					PopTransparent();
					PushTransparent(!Vars::Visuals::UI::ZoomFieldOfView.Value);
					{
						FSlider(Vars::Visuals::UI::ZoomFieldOfView);
					}
					PopTransparent();
					FToggle(Vars::Visuals::UI::RevealScoreboard, FToggleEnum::Left);
					FToggle(Vars::Visuals::UI::ScoreboardUtility, FToggleEnum::Right);
					FToggle(Vars::Visuals::UI::ScoreboardColors, FToggleEnum::Left);
					FToggle(Vars::Visuals::UI::CleanScreenshots, FToggleEnum::Right);
				} EndSection();
				if (Section("Thirdperson", 8))
				{
					FKeybind(Vars::Visuals::Thirdperson::Enabled, FKeybindEnum::Left);
					FToggle(Vars::Visuals::Thirdperson::Crosshair, FToggleEnum::Right);
					FSlider(Vars::Visuals::Thirdperson::Distance);
					FSlider(Vars::Visuals::Thirdperson::Right);
					FSlider(Vars::Visuals::Thirdperson::Up);
				} EndSection();
				if (Vars::Debug::Options.Value)
				{
					if (Section("##Debug"))
					{
						FText("Debug", { 5, 5 });
						if (FPopupButton("Debug", { 0, -5 }))
						{
							FToggle(Vars::Visuals::Thirdperson::Scale, FToggleEnum::Left);
							FToggle(Vars::Visuals::Thirdperson::Collide, FToggleEnum::Right);

							EndPopup();
						}
					} EndSection();
				}
				if (Section("Effects"))
				{
					FSDropdown(Vars::Visuals::Effects::BulletTracer, FDropdownEnum::Left);
					FSDropdown(Vars::Visuals::Effects::CritTracer, FDropdownEnum::Right);
					FSDropdown(Vars::Visuals::Effects::MedigunBeam, FDropdownEnum::Left);
					FSDropdown(Vars::Visuals::Effects::MedigunCharge, FDropdownEnum::Right);
					FSDropdown(Vars::Visuals::Effects::ProjectileTrail, FDropdownEnum::Left);
					FDropdown(Vars::Visuals::Effects::SpellFootsteps, FDropdownEnum::Right, -10);
					FColorPicker(Vars::Colors::SpellFootstep, FColorPickerEnum::SameLine | FColorPickerEnum::NoTooltip, {}, { H::Draw.Scale(10), H::Draw.Scale(40) });
					FDropdown(Vars::Visuals::Effects::RagdollEffects);
					FToggle(Vars::Visuals::Effects::DrawIconsThroughWalls);
					FToggle(Vars::Visuals::Effects::DrawDamageNumbersThroughWalls);
				} EndSection();
			}
			TableNextColumn();
			{
				if (Section("Removals", 8))
				{
					FToggle(Vars::Visuals::Removals::Interpolation, FToggleEnum::Left);
					PushTransparent(Vars::Visuals::Removals::Interpolation.Value);
					{
						FToggle(Vars::Visuals::Removals::Lerp, FToggleEnum::Right);
					}
					PopTransparent();
					FToggle(Vars::Visuals::Removals::Disguises, FToggleEnum::Left);
					FToggle(Vars::Visuals::Removals::Taunts, FToggleEnum::Right);
					FToggle(Vars::Visuals::Removals::Scope, FToggleEnum::Left);
					FToggle(Vars::Visuals::Removals::PostProcessing, FToggleEnum::Right);
					FToggle(Vars::Visuals::Removals::ScreenOverlays, FToggleEnum::Left);
					FToggle(Vars::Visuals::Removals::ScreenEffects, FToggleEnum::Right);
					FToggle(Vars::Visuals::Removals::ViewPunch, FToggleEnum::Left);
					FToggle(Vars::Visuals::Removals::AngleForcing, FToggleEnum::Right);
					FToggle(Vars::Visuals::Removals::Ragdolls, FToggleEnum::Left);
					FToggle(Vars::Visuals::Removals::Gibs, FToggleEnum::Right);
					FToggle(Vars::Visuals::Removals::MOTD, FToggleEnum::Left);
				} EndSection();
				if (Section("Viewmodel", 8))
				{
					FToggle(Vars::Visuals::Viewmodel::CrosshairAim, FToggleEnum::Left);
					FToggle(Vars::Visuals::Viewmodel::ViewmodelAim, FToggleEnum::Right);
					FSlider(Vars::Visuals::Viewmodel::OffsetX, FSliderEnum::Left);
					FSlider(Vars::Visuals::Viewmodel::Pitch, FSliderEnum::Right);
					FSlider(Vars::Visuals::Viewmodel::OffsetY, FSliderEnum::Left);
					FSlider(Vars::Visuals::Viewmodel::Yaw, FSliderEnum::Right);
					FSlider(Vars::Visuals::Viewmodel::OffsetZ, FSliderEnum::Left);
					FSlider(Vars::Visuals::Viewmodel::Roll, FSliderEnum::Right);
					PushTransparent(!Vars::Visuals::Viewmodel::SwayScale.Value || !Vars::Visuals::Viewmodel::SwayInterp.Value);
					{
						FSlider(Vars::Visuals::Viewmodel::SwayScale, FSliderEnum::Left);
						FSlider(Vars::Visuals::Viewmodel::SwayInterp, FSliderEnum::Right);
					}
					PopTransparent();
				} EndSection();

			}
			EndTable();
		}
		break;
	}
	case 2:
	{
		if (BeginTable("MenuTable", 2))
		{
			TableNextColumn();
			{
				if (Section("Settings", 8))
				{
					FColorPicker(Vars::Menu::Theme::Accent, FColorPickerEnum::Left);
					FColorPicker(Vars::Menu::Theme::Background, FColorPickerEnum::Right);
					FColorPicker(Vars::Menu::Theme::Active, FColorPickerEnum::Left);
					FColorPicker(Vars::Menu::Theme::Inactive, FColorPickerEnum::Right);

					FSDropdown(Vars::Menu::CheatTitle, FDropdownEnum::Left);
					FSDropdown(Vars::Menu::CheatTag, FDropdownEnum::Right);
					FKeybind(Vars::Menu::PrimaryKey, FKeybindEnum::Left, { Vars::Menu::SecondaryKey[DEFAULT_BIND], VK_LBUTTON, VK_RBUTTON });
					FKeybind(Vars::Menu::SecondaryKey, FKeybindEnum::Right, { Vars::Menu::PrimaryKey[DEFAULT_BIND], VK_LBUTTON, VK_RBUTTON });
				} EndSection();
			}
			TableNextColumn();
			{
				if (Section("Indicators"))
				{
					FDropdown(Vars::Menu::Indicators);
					if (FSlider(Vars::Menu::Scale))
						H::Fonts.Reload();
					if (FToggle(Vars::Menu::CheapText))
						H::Fonts.Reload();
				} EndSection();
				if (Vars::Debug::Options.Value)
				{
					if (Section("##Debug"))
					{
						FText("Debug", { 5, 5 });
						if (FPopupButton("Debug", { 0, -5 }))
						{
							FColorPicker(Vars::Colors::IndicatorGood, FColorPickerEnum::Left);
							FColorPicker(Vars::Colors::IndicatorTextGood, FColorPickerEnum::Right);
							FColorPicker(Vars::Colors::IndicatorBad, FColorPickerEnum::Left);
							FColorPicker(Vars::Colors::IndicatorTextBad, FColorPickerEnum::Right);
							FColorPicker(Vars::Colors::IndicatorMid, FColorPickerEnum::Left);
							FColorPicker(Vars::Colors::IndicatorTextMid, FColorPickerEnum::Right);
							FColorPicker(Vars::Colors::IndicatorMisc, FColorPickerEnum::Left);
							FColorPicker(Vars::Colors::IndicatorTextMisc, FColorPickerEnum::Right);

							EndPopup();
						}
					}
					EndSection();
				}
			}
			EndTable();
		}
		break;
	}
	case 3:
	{
		if (BeginTable("VisualsWorldTable", 1))
		{
			TableNextColumn();
			if (Section("World"))
			{
				FDropdown(Vars::Visuals::World::Modulations);
				FSDropdown(Vars::Visuals::World::WorldTexture, FDropdownEnum::Left);
				FSDropdown(Vars::Visuals::World::SkyboxChanger, FDropdownEnum::Right);
				PushTransparent(!(Vars::Visuals::World::Modulations.Value & Vars::Visuals::World::ModulationsEnum::World));
				{
					FColorPicker(Vars::Colors::WorldModulation, FColorPickerEnum::Left);
				}
				PopTransparent();
				PushTransparent(!(Vars::Visuals::World::Modulations.Value & Vars::Visuals::World::ModulationsEnum::Sky));
				{
					FColorPicker(Vars::Colors::SkyModulation, FColorPickerEnum::Right);
				}
				PopTransparent();
				PushTransparent(!(Vars::Visuals::World::Modulations.Value & Vars::Visuals::World::ModulationsEnum::Prop));
				{
					FColorPicker(Vars::Colors::PropModulation, FColorPickerEnum::Left);
				}
				PopTransparent();
				PushTransparent(!(Vars::Visuals::World::Modulations.Value & Vars::Visuals::World::ModulationsEnum::Particle));
				{
					FColorPicker(Vars::Colors::ParticleModulation, FColorPickerEnum::Right);
				}
				PopTransparent();
				PushTransparent(!(Vars::Visuals::World::Modulations.Value & Vars::Visuals::World::ModulationsEnum::Fog));
				{
					FColorPicker(Vars::Colors::FogModulation, FColorPickerEnum::Left);
				}
				PopTransparent();
				FToggle(Vars::Visuals::World::NearPropFade, FToggleEnum::Left);
				FToggle(Vars::Visuals::World::NoPropFade, FToggleEnum::Right);
			} EndSection();
			EndTable();
		}
		break;
	}

	}
}

void CMenu::MenuMisc(int iTab)
{
	using namespace ImGui;

	switch (iTab)
	{
	case 0:
	{
		if (BeginTable("MiscTable", 2))
		{
			TableNextColumn();
			{
				if (Section("Movement"))
				{
					FDropdown(Vars::Misc::Movement::AutoStrafe);
					PushTransparent(Vars::Misc::Movement::AutoStrafe.Value != Vars::Misc::Movement::AutoStrafeEnum::Directional);
					{
						FSlider(Vars::Misc::Movement::AutoStrafeTurnScale, FSliderEnum::Left);
						FSlider(Vars::Misc::Movement::AutoStrafeMaxDelta, FSliderEnum::Right);
					}
					PopTransparent();
					FToggle(Vars::Misc::Movement::Bunnyhop, FToggleEnum::Left);
					FToggle(Vars::Misc::Movement::EdgeJump, FToggleEnum::Right);
					FToggle(Vars::Misc::Movement::AutoJumpbug, FToggleEnum::Left);
					FToggle(Vars::Misc::Movement::BreakJump, FToggleEnum::Right);
					FToggle(Vars::Misc::Movement::AutoRocketJump, FToggleEnum::Left);
					FToggle(Vars::Misc::Movement::AutoCTap, FToggleEnum::Right);
					FToggle(Vars::Misc::Movement::AutoFaNJump, FToggleEnum::Left);
					FToggle(Vars::Misc::Movement::AutoRevJump, FToggleEnum::Right);
					FToggle(Vars::Misc::Movement::FastStop, FToggleEnum::Left);
					FToggle(Vars::Misc::Movement::FastAccelerate, FToggleEnum::Right);
					FToggle(Vars::Misc::Movement::DuckSpeed, FToggleEnum::Left);
					FToggle(Vars::Misc::Movement::ShieldTurnRate, FToggleEnum::Right);
					FToggle(Vars::Misc::Movement::NoPush, FToggleEnum::Left);
					FToggle(Vars::Misc::Movement::MovementLock, FToggleEnum::Right);
					FToggle(Vars::Misc::Movement::JumpbugIndicator, FToggleEnum::Left);
				} EndSection();
				if (Vars::Debug::Options.Value)
				{
					if (Section("##Debug"))
					{
						FText("Debug", { 5, 5 });
						if (FPopupButton("Debug", { 0, -5 }))
						{
							FSlider(Vars::Misc::Movement::AutoRocketJumpChokeGrounded, FToggleEnum::Left);
							FSlider(Vars::Misc::Movement::AutoRocketJumpChokeAir, FToggleEnum::Right);
							FSlider(Vars::Misc::Movement::AutoRocketJumpSkipGround, FToggleEnum::Left);
							FSlider(Vars::Misc::Movement::AutoRocketJumpSkipAir, FToggleEnum::Right);
							FSlider(Vars::Misc::Movement::AutoRocketJumpTimingOffset, FToggleEnum::Left);
							FSlider(Vars::Misc::Movement::AutoRocketJumpApplyAbove, FToggleEnum::Right);

							EndPopup();
						}
					} EndSection();
				}
				if (Section("Automation"))
				{
					FDropdown(Vars::Misc::Automation::AntiBackstab);
					FToggle(Vars::Misc::Automation::TauntControl, FToggleEnum::Left);
					FToggle(Vars::Misc::Automation::KartControl, FToggleEnum::Right);
					FToggle(Vars::Misc::Automation::AntiAutobalance, FToggleEnum::Left);
					FToggle(Vars::Misc::Automation::AntiAFK, FToggleEnum::Right);
					FToggle(Vars::Misc::Automation::AutoF2Ignored, FToggleEnum::Left);
					FToggle(Vars::Misc::Automation::AutoF1Priority, FToggleEnum::Right);
					FToggle(Vars::Misc::Automation::AcceptItemDrops);
				} EndSection();
				if (Section("Mann vs. Machine", 8))
				{
					FToggle(Vars::Misc::MannVsMachine::InstantRespawn, FToggleEnum::Left);
					FToggle(Vars::Misc::MannVsMachine::InstantRevive, FToggleEnum::Right);
					FToggle(Vars::Misc::MannVsMachine::AllowInspect);
				} EndSection();
			}
			TableNextColumn();
			{
				if (Section("Exploits", 8))
				{
					FToggle(Vars::Misc::Exploits::PureBypass, FToggleEnum::Left);
					FToggle(Vars::Misc::Exploits::CheatsBypass, FToggleEnum::Right);
					FToggle(Vars::Misc::Exploits::UnlockCVars, FToggleEnum::Left);
					FToggle(Vars::Misc::Exploits::EquipRegionUnlock, FToggleEnum::Right);
					FToggle(Vars::Misc::Exploits::BackpackExpander, FToggleEnum::Left);
					FToggle(Vars::Misc::Exploits::NoisemakerSpam, FToggleEnum::Right);
					FToggle(Vars::Misc::Exploits::PingReducer, FToggleEnum::Left);
					PushTransparent(!Vars::Misc::Exploits::PingReducer.Value);
					{
						FSlider(Vars::Misc::Exploits::PingTarget, FSliderEnum::Right);
					}
					PopTransparent();
				} EndSection();
				if (Section("Game", 8))
				{
					FToggle(Vars::Misc::Game::NetworkFix, FToggleEnum::Left);
					FToggle(Vars::Misc::Game::SetupBonesOptimization, FToggleEnum::Right);
					FToggle(Vars::Misc::Game::AntiCheatCompatibility);
				} EndSection();
				if (Vars::Debug::Options.Value)
				{
					if (Section("##Debug AntiCheat"))
					{
						FText("Debug", { 5, 5 });
						if (FPopupButton("Debug", { 0, -5 }))
						{
							FToggle(Vars::Misc::Game::AntiCheatCritHack);

							EndPopup();
						}
					} EndSection();
				}
				if (Section("Queueing"))
				{
					FDropdown(Vars::Misc::Queueing::ForceRegions);
					FToggle(Vars::Misc::Queueing::ExtendQueue, FToggleEnum::Left);
					FToggle(Vars::Misc::Queueing::AutoCasualQueue, FToggleEnum::Right);
				} EndSection();
				if (Section("Sound"))
				{
					FDropdown(Vars::Misc::Sound::Block);
					FToggle(Vars::Misc::Sound::HitsoundAlways, FToggleEnum::Left);
					FToggle(Vars::Misc::Sound::RemoveDSP, FToggleEnum::Right);
					FToggle(Vars::Misc::Sound::GiantWeaponSounds);
				} EndSection();
			}
			EndTable();
		}
		break;
	}
	}
}

void CMenu::MenuLogs(int iTab)
{
	using namespace ImGui;

	switch (iTab)
	{
	case 0:
	{
		if (Section("Players"))
		{
			if (I::EngineClient->IsInGame())
			{
				std::lock_guard tLock(m_tMutex);
				const auto& vPlayers = F::PlayerUtils.m_vPlayerCache;

				std::unordered_map<uint64_t, std::vector<const ListPlayer*>> mParties = {};
				int iPartyCount = 0;
				for (auto& tPlayer : vPlayers)
				{
					if (tPlayer.m_iParty)
					{
						mParties[tPlayer.m_iParty].push_back(&tPlayer);
						iPartyCount = std::max(iPartyCount, tPlayer.m_iParty);
					}
				}

				auto fGetTeamColor = [&](int iTeam, bool bAlive)
				{
					switch (iTeam)
					{
					case 3: return Color_t(100, 150, 200, bAlive ? 255 : 127).Lerp(Vars::Menu::Theme::Background.Value, 0.5f, LerpEnum::NoAlpha);
					case 2: return Color_t(255, 100, 100, bAlive ? 255 : 127).Lerp(Vars::Menu::Theme::Background.Value, 0.5f, LerpEnum::NoAlpha);
					}
					return Color_t(127, 127, 127, 255).Lerp(Vars::Menu::Theme::Background.Value, 0.5f, LerpEnum::NoAlpha);
				};
				auto fDrawPlayer = [&](const ListPlayer& tPlayer, int x, int y)
				{
					ImVec2 vOriginalPos = { !x ? GetStyle().WindowPadding.x : GetWindowWidth() / 2 + GetStyle().WindowPadding.x / 2, H::Draw.Scale(35 + 36 * y) };

					float flWidth = GetWindowWidth() / 2 - GetStyle().WindowPadding.x * 1.5f;
					float flHeight = H::Draw.Scale(28);
					ImColor tColor = ColorByteToFloat(fGetTeamColor(tPlayer.m_iTeam, tPlayer.m_bAlive));
					ImVec2 vDrawPos = GetDrawPos() + vOriginalPos;
					GetWindowDrawList()->AddRectFilled(vDrawPos, vDrawPos + ImVec2(flWidth, flHeight), tColor, H::Draw.Scale(4));

					bool bPopup = false;
					bool bIcon = tPlayer.m_bLocal || F::Spectate.GetTarget(true) == tPlayer.m_iUserID || tPlayer.m_bFriend || tPlayer.m_bParty;
					float flBarWidth = 0.f;

					if (!tPlayer.m_bFake)
					{
						std::vector<PriorityLabel_t> vLabels = {};
						std::vector<std::pair<PriorityLabel_t*, int>> vTags = {};
						if (int iParty = tPlayer.m_iParty)
						{
							auto pTag = &F::PlayerUtils.m_vTags[F::PlayerUtils.TagToIndex(PARTY_TAG)];
							if (!--iParty)
								vTags.emplace_back(pTag, 0);
							else
								vLabels.emplace_back(std::format("{}: {}", pTag->m_sName, iParty), pTag->m_tColor.HueShift(iParty * 360.f / iPartyCount));
						}
						if (tPlayer.m_bF2P)
						{
							auto pTag = &F::PlayerUtils.m_vTags[F::PlayerUtils.TagToIndex(F2P_TAG)];
							vTags.emplace_back(pTag, 0);
						}
						for (auto& iID : F::PlayerUtils.GetPlayerTags(tPlayer.m_uAccountID))
						{
							if (auto pTag = F::PlayerUtils.GetTag(iID))
								vTags.emplace_back(pTag, iID);
						}

						if (!vLabels.empty() || !vTags.empty())
						{
							PushFont(F::Render.FontSmall);
							flBarWidth = H::Draw.Scale(4);
							for (auto& tTag : vLabels)
								flBarWidth += FCalcTextSize(tTag.m_sName.c_str()).x + H::Draw.Scale(14);
							for (auto& [pTag, iID] : vTags)
								flBarWidth += FCalcTextSize(pTag->m_sName.c_str()).x + H::Draw.Scale(iID ? 29 : 14);
							flBarWidth = std::min(flBarWidth, std::max(flWidth - FCalcTextSize(tPlayer.m_sName.c_str(), F::Render.FontRegular).x - H::Draw.Scale(bIcon ? 33 : 14), flWidth / 2));

							SetCursorPos(vOriginalPos + ImVec2(flWidth - floorf(flBarWidth), 0));
							if (BeginChild(std::format("TagBar{}", tPlayer.m_iUserID).c_str(), { flBarWidth, flHeight }, ImGuiWindowFlags_None, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoBackground))
							{
								const auto vDrawPos = GetDrawPos();
								float flTagOffset = H::Draw.Scale(4);
								auto fDrawTag = [&](PriorityLabel_t& tTag, int iID)
								{
									ImColor tTagColor = ColorByteToFloat(tTag.m_tColor);
									float flTagWidth = FCalcTextSize(tTag.m_sName.c_str()).x + H::Draw.Scale(!iID ? 10 : 25);
									float flTagHeight = H::Draw.Scale(20);
									ImVec2 vTagPos = { flTagOffset, H::Draw.Scale(4) };

									GetWindowDrawList()->AddRectFilled(vDrawPos + vTagPos, vDrawPos + vTagPos + ImVec2(flTagWidth, flTagHeight), tTagColor, H::Draw.Scale(4));
									SetCursorPos(vTagPos + ImVec2(H::Draw.Scale(5), H::Draw.Scale(3)));
									TextColored(ColorFloatToByte(tColor).Blend(tTag.m_tColor).IsColorBright() ? ImVec4(0, 0, 0, 1) : ImVec4(1, 1, 1, 1), tTag.m_sName.c_str());
									if (iID)
									{
										SetCursorPos(vTagPos + ImVec2(flTagWidth - H::Draw.Scale(22), H::Draw.Scale(-2)));
										if (IconButton(ICON_MD_CANCEL))
											F::PlayerUtils.RemoveTag(tPlayer.m_uAccountID, iID, true, tPlayer.m_sName.c_str());
									}

									flTagOffset += flTagWidth + H::Draw.Scale(4);
								};

								for (auto& tTag : vLabels)
									fDrawTag(tTag, 0);
								for (auto& [pTag, iID] : vTags)
									fDrawTag(*pTag, iID);
								SetCursorPosX(flTagOffset); DebugDummy({});
							} EndChild();
							PopFont();

							bPopup = IsItemHovered() && IsMouseReleased(ImGuiMouseButton_Right);
						}
					}

					int lOffset = H::Draw.Scale(10);
					if (bIcon)
					{
						lOffset += H::Draw.Scale(19);
						SetCursorPos(vOriginalPos + ImVec2(H::Draw.Scale(7), H::Draw.Scale(6)));
						if (tPlayer.m_bLocal)
							IconImage(ICON_MD_PERSON);
						else if (F::Spectate.GetTarget(true) == tPlayer.m_iUserID)
							IconImage(ICON_MD_VISIBILITY);
						else if (tPlayer.m_bFriend)
							IconImage(ICON_MD_GROUP);
						else if (tPlayer.m_bParty)
							IconImage(ICON_MD_GROUPS);
					}
					SetCursorPos(vOriginalPos + ImVec2(lOffset, H::Draw.Scale(7)));
					auto sName = TruncateText(tPlayer.m_sName, flWidth - lOffset - flBarWidth);
					FText(sName.c_str());
					lOffset += FCalcTextSize(sName.c_str()).x + H::Draw.Scale(8);

					SetCursorPos(vOriginalPos);
					Button(std::format("##{}", tPlayer.m_iUserID).c_str(), { flWidth, flHeight });
					bPopup |= IsItemHovered() && IsMouseReleased(ImGuiMouseButton_Right);

					if (bPopup)
						OpenPopup(std::format("RightClicked{}", tPlayer.m_iUserID).c_str());

					if (FBeginPopup(std::format("RightClicked{}", tPlayer.m_iUserID).c_str()))
					{
						PushStyleVar(ImGuiStyleVar_ItemSpacing, { H::Draw.Scale(8), H::Draw.Scale(8) });

						if (!tPlayer.m_bFake)
						{
							if (FSelectable("Profile"))
								I::SteamFriends->ActivateGameOverlayToUser("steamid", CSteamID(tPlayer.m_uAccountID, k_EUniversePublic, k_EAccountTypeIndividual));
							if (FSelectable("History"))
								I::SteamFriends->ActivateGameOverlayToWebPage(std::format("https://steamhistory.net/id/{}", CSteamID(tPlayer.m_uAccountID, k_EUniversePublic, k_EAccountTypeIndividual).ConvertToUint64()).c_str());
						}

						if (FSelectable(F::Spectate.GetTarget(true) == tPlayer.m_iUserID ? "Unspectate" : "Spectate"))
							F::Spectate.SetTarget(tPlayer.m_iUserID);

						if (!I::EngineClient->IsPlayingDemo() && FBeginMenu("Votekick"))
						{
							if (IsItemHovered() && IsMouseDown(ImGuiMouseButton_Left))
							{
								I::ClientState->SendStringCmd(std::format("callvote Kick \"{}\"", tPlayer.m_iUserID).c_str());
								CloseCurrentPopup();
							}
							if (FSelectable("No reason"))
								I::ClientState->SendStringCmd(std::format("callvote Kick \"{} other\"", tPlayer.m_iUserID).c_str());
							if (FSelectable("Cheating"))
								I::ClientState->SendStringCmd(std::format("callvote Kick \"{} cheating\"", tPlayer.m_iUserID).c_str());
							if (FSelectable("Idle"))
								I::ClientState->SendStringCmd(std::format("callvote Kick \"{} idle\"", tPlayer.m_iUserID).c_str());
							if (FSelectable("Scamming"))
								I::ClientState->SendStringCmd(std::format("callvote Kick \"{} scamming\"", tPlayer.m_iUserID).c_str());

							ImGui::EndMenu();
						}

						if (!tPlayer.m_bFake)
						{
							if (FBeginMenu("Add tag"))
							{
								for (auto it = F::PlayerUtils.m_vTags.begin(); it != F::PlayerUtils.m_vTags.end(); it++)
								{
									int iID = std::distance(F::PlayerUtils.m_vTags.begin(), it);
									auto& tTag = *it;
									if (!tTag.m_bAssignable || F::PlayerUtils.HasTag(tPlayer.m_uAccountID, iID))
										continue;

									ImVec4 tColor = ColorByteToVec(tTag.m_tColor);
									PushStyleColor(ImGuiCol_Text, tColor);
									tColor.x /= 3; tColor.y /= 3; tColor.z /= 3;
									if (FSelectable(tTag.m_sName.c_str(), tColor))
										F::PlayerUtils.AddTag(tPlayer.m_uAccountID, iID, true, tPlayer.m_sName.c_str());
									PopStyleColor();
								}

								ImGui::EndMenu();
							}
							if (FBeginMenu("Alias"))
							{
								bool bHasAlias = F::PlayerUtils.m_mPlayerAliases.contains(tPlayer.m_uAccountID);
								static std::string sInput = "";

								bool bEnter = FInputText("Alias...", sInput, H::Draw.Scale(150), ImGuiInputTextFlags_EnterReturnsTrue);
								if (!IsItemFocused())
									sInput = bHasAlias ? F::PlayerUtils.m_mPlayerAliases[tPlayer.m_uAccountID] : "";
								if (bEnter)
								{
									if (sInput.empty() && bHasAlias)
									{
										F::Output.AliasChanged(tPlayer.m_sName.c_str(), "Removed", F::PlayerUtils.m_mPlayerAliases[tPlayer.m_uAccountID].c_str());

										F::PlayerUtils.m_mPlayerAliases.erase(tPlayer.m_uAccountID);
										F::PlayerUtils.m_bSave = true;
									}
									else if (!sInput.empty())
									{
										F::PlayerUtils.m_mPlayerAliases[tPlayer.m_uAccountID] = sInput;
										F::PlayerUtils.m_bSave = true;

										F::Output.AliasChanged(tPlayer.m_sName.c_str(), bHasAlias ? "Changed" : "Added", sInput.c_str());
									}
								}

								ImGui::EndMenu();
							}
						}

						if (Vars::Resolver::Enabled.Value && !tPlayer.m_bLocal && !I::EngineClient->IsPlayingDemo())
						{
							if (FBeginMenu("Set yaw"))
							{
								static std::vector<std::pair<const char*, float>> vYaws = {
									{ "Auto", 0.f },
									{ "Forward", 0.f },
									{ "Left", 90.f },
									{ "Right", -90.f },
									{ "Backwards", 180.f }
								};
								for (auto& [sYaw, flValue] : vYaws)
								{
									if (FSelectable(sYaw))
									{
										switch (FNV1A::Hash32(sYaw))
										{
										case FNV1A::Hash32Const("Auto"):
											F::Resolver.SetYaw(tPlayer.m_iUserID, 0.f, true);
											break;
										default:
											F::Resolver.SetYaw(tPlayer.m_iUserID, flValue);
										}
									}
								}

								ImGui::EndMenu();
							}
							if (FBeginMenu("Set pitch"))
							{
								static std::vector<std::pair<const char*, float>> vPitches = {
									{ "Auto", 0.f },
									{ "Up", -90.f },
									{ "Down", 90.f },
									{ "Zero", 0.f },
									{ "Inverse", 0.f }
								};
								for (auto& [sPitch, flValue] : vPitches)
								{
									if (FSelectable(sPitch))
									{
										switch (FNV1A::Hash32(sPitch))
										{
										case FNV1A::Hash32Const("Auto"):
											F::Resolver.SetPitch(tPlayer.m_iUserID, 0.f, false, true);
											break;
										case FNV1A::Hash32Const("Inverse"):
											F::Resolver.SetPitch(tPlayer.m_iUserID, 0.f, true);
											break;
										default:
											F::Resolver.SetPitch(tPlayer.m_iUserID, flValue);
										}
									}
								}

								ImGui::EndMenu();
							}
							if (FBeginMenu("Set view"))
							{
								static std::vector<std::pair<const char*, bool>> vPitches = {
									{ "Offset from static view", true },
									{ "Offset from view to local", false }
								};
								for (auto& [sPitch, bValue] : vPitches)
								{
									if (FSelectable(sPitch))
										F::Resolver.SetView(tPlayer.m_iUserID, bValue);
								}

								ImGui::EndMenu();
							}
							if (FBeginMenu("Set minwalk"))
							{
								static std::vector<std::pair<const char*, bool>> vPitches = {
									{ "Minwalk on", true },
									{ "Minwalk off", false }
								};
								for (auto& [sPitch, bValue] : vPitches)
								{
									if (FSelectable(sPitch))
										F::Resolver.SetMinwalk(tPlayer.m_iUserID, bValue);
								}

								ImGui::EndMenu();
							}
						}

						if (mParties.contains(tPlayer.m_iParty))
						{
							Divider(H::Draw.Scale(1), 0);

							TextColored(F::Render.Inactive.Value, "Partied:");
							for (auto& pPlayer2 : mParties[tPlayer.m_iParty])
								TextColored(F::Render.Inactive.Value, pPlayer2->m_sName.c_str());
						}

						if (tPlayer.m_iLevel != -2)
						{
							Divider(H::Draw.Scale(1), 0);

							std::string sLevel = "T? L?";
							if (tPlayer.m_iLevel != -1)
							{
								int iTier = std::max(ceilf(tPlayer.m_iLevel / 150.f), 1.f);
								int iLevel = ((tPlayer.m_iLevel - 1) % 150) + 1;
								sLevel = std::format("T{} L{}", iTier, iLevel);
							}
							TextColored(F::Render.Inactive.Value, sLevel.c_str());
						}

						PopStyleVar();
						EndPopup();
					}
				};

				std::vector<ListPlayer> vBlu, vRed, vOther;
				for (auto& tPlayer : vPlayers)
				{
					switch (tPlayer.m_iTeam)
					{
					case 3: vBlu.push_back(tPlayer); break;
					case 2: vRed.push_back(tPlayer); break;
					default: vOther.push_back(tPlayer); break;
					}
				}

				int iBlu = 0, iRed = 0;
				for (size_t i = 0; i < vBlu.size(); i++)
				{
					fDrawPlayer(vBlu[i], 0, int(i));
					iBlu++;
				}
				for (size_t i = 0; i < vRed.size(); i++)
				{
					fDrawPlayer(vRed[i], 1, int(i));
					iRed++;
				}
				if (vOther.empty())
				{
					SetCursorPos({ 0, H::Draw.Scale(36 * std::max(iBlu, iRed) - 1) }); DebugDummy({ 0, H::Draw.Scale(28) });
				}
				else
				{
					size_t iMax = std::max(iBlu, iRed);
					for (size_t i = 0; i < vOther.size(); i++)
						fDrawPlayer(vOther[i], i % 2, int(iMax + i / 2));
				}
			}
			else
			{
				SetCursorPos({ H::Draw.Scale(15), H::Draw.Scale(40) });
				FText("Not ingame");
				DebugDummy({ 0, H::Draw.Scale(8) });
			}
		} EndSection();
		if (Section("Tags"))
		{
			static int iID = -1;
			static PriorityLabel_t tTag = {};

			auto vTable = WidgetTable(3, H::Draw.Scale(48), { GetWindowWidth() / 2, GetWindowWidth() / 2 - H::Draw.Scale(90) - GetStyle().WindowPadding.x });

			if (BeginWidgetTable(0, vTable))
			{
				FSDropdown("Name", &tTag.m_sName, {}, FDropdownEnum::Left | FSDropdownEnum::AutoUpdate, -10);
				FColorPicker("Color", &tTag.m_tColor, FColorPickerEnum::SameLine, {}, { H::Draw.Scale(10), H::Draw.Scale(40) });

				PushDisabled(iID == DEFAULT_TAG || iID == IGNORED_TAG);
				{
					int iLabel = Disabled ? 0 : tTag.m_bLabel;
					FDropdown("Type", &iLabel, { "Priority", "Label" }, {}, FDropdownEnum::Right);
					tTag.m_bLabel = iLabel;
					if (Disabled)
						tTag.m_bLabel = false;
				}
				PopDisabled();
			} EndChild();

			if (BeginWidgetTable(1, vTable))
			{
				PushTransparent(tTag.m_bLabel);
				{
					SetCursorPosY(GetCursorPos().y + H::Draw.Scale(12));
					FSlider("Priority", &tTag.m_iPriority, -10, 10);
				}
				PopTransparent();
			} EndChild();

			if (BeginWidgetTable(2, vTable))
			{
				bool bCreate = false, bClear = false;

				SetCursorPos({ GetWindowWidth() - H::Draw.Scale(95), 0 });
				PushDisabled(tTag.m_sName.empty());
				{
					bCreate = FButton(iID != -1 ? ICON_MD_SETTINGS : ICON_MD_ADD, FButtonEnum::None, { 40, 40 }, 0, F::Render.IconFont);
				}
				PopDisabled();

				SetCursorPos({ GetWindowWidth() - H::Draw.Scale(47), 0 });
				bClear = FButton(ICON_MD_CLEAR, FButtonEnum::None, { 40, 40 }, 0, F::Render.IconFont);

				if (bCreate)
				{
					F::PlayerUtils.m_bSave = true;
					if (iID > -1 || iID < F::PlayerUtils.m_vTags.size())
					{
						F::PlayerUtils.m_vTags[iID].m_sName = tTag.m_sName;
						F::PlayerUtils.m_vTags[iID].m_tColor = tTag.m_tColor;
						F::PlayerUtils.m_vTags[iID].m_iPriority = tTag.m_iPriority;
						F::PlayerUtils.m_vTags[iID].m_bLabel = tTag.m_bLabel;
					}
					else
						F::PlayerUtils.m_vTags.push_back(tTag);
				}
				if (bCreate || bClear)
				{
					iID = -1;
					tTag = {};
				}
			} EndChild();

			auto fDrawTag = [](std::vector<PriorityLabel_t>::iterator it, PriorityLabel_t& _tTag, int y)
			{
				int _iID = std::distance(F::PlayerUtils.m_vTags.begin(), it);

				ImVec2 vOriginalPos = { !_tTag.m_bLabel ? GetStyle().WindowPadding.x : GetWindowWidth() * 2 / 3 + GetStyle().WindowPadding.x / 2, H::Draw.Scale(96 + 36 * y) };

				float flWidth = GetWindowWidth() * (_tTag.m_bLabel ? 1.f / 3 : 2.f / 3) - GetStyle().WindowPadding.x * 1.5f;
				float flHeight = H::Draw.Scale(28);
				ImColor tColor = ColorByteToFloat(_tTag.m_tColor.Lerp(Vars::Menu::Theme::Background.Value, 0.5f, LerpEnum::NoAlpha));
				ImVec2 vDrawPos = GetDrawPos() + vOriginalPos;
				if (iID != _iID)
					GetWindowDrawList()->AddRectFilled(vDrawPos, vDrawPos + ImVec2(flWidth, flHeight), tColor, H::Draw.Scale(4));
				else
				{
					ImColor tColor2 = { tColor.Value.x * 1.1f, tColor.Value.y * 1.1f, tColor.Value.z * 1.1f, tColor.Value.w };
					GetWindowDrawList()->AddRectFilled(vDrawPos, vDrawPos + ImVec2(flWidth, flHeight), tColor2, H::Draw.Scale(4));

					tColor2 = ColorByteToFloat(_tTag.m_tColor.Lerp(Vars::Menu::Theme::Background.Value, 0.25f, LerpEnum::NoAlpha));
					float flInset = H::Draw.Scale(0.5f) - 0.5f;
					GetWindowDrawList()->AddRect(vDrawPos + ImVec2(flInset, flInset), vDrawPos + ImVec2(flWidth - flInset, flHeight - flInset), tColor2, H::Draw.Scale(4), ImDrawFlags_None, H::Draw.Scale());
				}

				SetCursorPos(vOriginalPos + ImVec2(H::Draw.Scale(9), H::Draw.Scale(7)));
				FText(TruncateText(_tTag.m_sName, _tTag.m_bLabel ? flWidth - H::Draw.Scale(38) : flWidth / 2 - H::Draw.Scale(20)).c_str());

				if (!_tTag.m_bLabel)
				{
					SetCursorPos(vOriginalPos + ImVec2(flWidth / 2, H::Draw.Scale(7)));
					FText(std::format("{}", _tTag.m_iPriority).c_str());
				}

				bool bDelete = false;
				if (!_tTag.m_bLocked)
				{
					SetCursorPos(vOriginalPos + ImVec2(flWidth - H::Draw.Scale(26), H::Draw.Scale(2)));
					bDelete = IconButton(ICON_MD_DELETE);
				}
				else
				{
					SetCursorPos(vOriginalPos + ImVec2(flWidth - H::Draw.Scale(22), H::Draw.Scale(6)));
					switch (F::PlayerUtils.IndexToTag(_iID))
					{
					case IGNORED_TAG: IconImage(ICON_MD_DO_NOT_DISTURB); break;
					case CHEATER_TAG: IconImage(ICON_MD_FLAG); break;
					case FRIEND_TAG: IconImage(ICON_MD_GROUP); break;
					case PARTY_TAG: IconImage(ICON_MD_GROUPS); break;
					case F2P_TAG: IconImage(ICON_MD_MONEY_OFF); break;
					}
				}

				SetCursorPos(vOriginalPos);
				bool bClicked = Button(std::format("##{}", _tTag.m_sName).c_str(), { flWidth, flHeight });
				bool bPopup = IsItemClicked(ImGuiMouseButton_Right);

				if (bClicked)
				{
					iID = _iID;
					tTag.m_sName = _tTag.m_sName;
					tTag.m_tColor = _tTag.m_tColor;
					tTag.m_iPriority = _tTag.m_iPriority;
					tTag.m_bLabel = _tTag.m_bLabel;
				}
				else if (bPopup)
					OpenPopup(std::format("RightClicked{}", _iID).c_str());
				else if (bDelete)
					OpenPopup(std::format("DeleteTag{}", _iID).c_str());

				if (FBeginPopup(std::format("RightClicked{}", _iID).c_str()))
				{
					PushStyleVar(ImGuiStyleVar_ItemSpacing, { H::Draw.Scale(8), 0 });

					auto& _tTag2 = *it;
					bool bSave = false;

					{
						static std::string sInput = "";

						bool bEnter = FInputText("Name...", sInput, H::Draw.Scale(284), ImGuiInputTextFlags_EnterReturnsTrue);
						if (!IsItemFocused())
							sInput = _tTag2.m_sName;
						if (bEnter)
						{
							_tTag2.m_sName = sInput;
							bSave = true;
						}
					}

					PushDisabled(_iID == DEFAULT_TAG || _iID == IGNORED_TAG);
					{
						int iLabel = Disabled ? 0 : _tTag2.m_bLabel;
						if (FDropdown("Type##", &iLabel, { "Priority", "Label" }))
							bSave = true;
						_tTag2.m_bLabel = iLabel;
						if (Disabled)
							_tTag2.m_bLabel = false;
					}
					PopDisabled();
					if (FSlider("Priority##", &_tTag2.m_iPriority, -10, 10))
						bSave = true;

					if (bSave)
						F::PlayerUtils.m_bSave = true;

					PopStyleVar();
					EndPopup();
				}
				else if (FBeginPopupModal(std::format("DeleteTag{}", _iID).c_str()))
				{
					FText(std::format("Do you really want to delete '{}'?", _tTag.m_sName).c_str());

					if (FButton("Yes", FButtonEnum::Left))
					{
						F::PlayerUtils.m_vTags.erase(it);
						F::PlayerUtils.m_bSave = F::PlayerUtils.m_bSave = true;

						for (auto& vTags : F::PlayerUtils.m_mPlayerTags | std::views::values)
						{
							for (auto it = vTags.begin(); it != vTags.end();)
							{
								if (_iID == *it)
									vTags.erase(it);
								else
								{
									if (_iID < *it)
										(*it)--;
									it++;
								}
							}
						}

						if (iID == _iID)
						{
							iID = -1;
							tTag = {};
						}
						else if (iID > _iID)
							iID--;

						CloseCurrentPopup();
					}
					if (FButton("No", FButtonEnum::Right | FButtonEnum::SameLine))
						CloseCurrentPopup();

					EndPopup();
				}
			};

			PushStyleColor(ImGuiCol_Text, F::Render.Inactive.Value);
			SetCursorPos({ H::Draw.Scale(13), H::Draw.Scale(80) }); FText("Priorities");
			SetCursorPos({ GetWindowWidth() * 2 / 3 + H::Draw.Scale(9), H::Draw.Scale(80) }); FText("Labels");
			PopStyleColor();

			std::vector<std::pair<std::vector<PriorityLabel_t>::iterator, PriorityLabel_t>> vPriorities = {}, vLabels = {};
			for (auto it = F::PlayerUtils.m_vTags.begin(); it != F::PlayerUtils.m_vTags.end(); it++)
			{
				auto& _tTag = *it;

				if (!_tTag.m_bLabel)
					vPriorities.emplace_back(it, _tTag);
				else
					vLabels.emplace_back(it, _tTag);
			}

			std::sort(vPriorities.begin(), vPriorities.end(), [&](const auto& a, const auto& b) -> bool
			{
				if (std::distance(F::PlayerUtils.m_vTags.begin(), a.first) == DEFAULT_TAG)
					return true;
				if (std::distance(F::PlayerUtils.m_vTags.begin(), b.first) == DEFAULT_TAG)
					return false;

				if (a.second.m_iPriority != b.second.m_iPriority)
					return a.second.m_iPriority > b.second.m_iPriority;

				return a.second.m_sName < b.second.m_sName;
			});
			std::sort(vLabels.begin(), vLabels.end(), [&](const auto& a, const auto& b) -> bool
			{
				if (a.second.m_iPriority != b.second.m_iPriority)
					return a.second.m_iPriority > b.second.m_iPriority;

				return a.second.m_sName < b.second.m_sName;
			});

			int iPriorities = 0, iLabels = 0;
			for (auto& [it, _tTag] : vPriorities)
			{
				fDrawTag(it, _tTag, iPriorities);
				iPriorities++;
			}
			for (auto& [it, _tTag] : vLabels)
			{
				fDrawTag(it, _tTag, iLabels);
				iLabels++;
			}
			SetCursorPos({ 0, H::Draw.Scale(60 + 36 * std::max(iPriorities, iLabels)) }); DebugDummy({ 0, H::Draw.Scale(28) });
		} EndSection();
		{
			PushDisabled(F::PlayerUtils.m_bLoad);
			{
				SetCursorPosY(GetCursorPosY() - H::Draw.Scale(8));
				if (FButton(ICON_MD_SYNC, FButtonEnum::None, { 30, 30 }, 0, F::Render.IconFont))
					F::PlayerUtils.m_bLoad = true;

				if (FButton(ICON_MD_FOLDER, FButtonEnum::Fit | FButtonEnum::SameLine, { 30, 30 }, 0, F::Render.IconFont))
					ShellExecuteA(NULL, NULL, F::Configs.m_sCorePath.c_str(), NULL, NULL, SW_SHOWNORMAL);

				if (FButton("Export", FButtonEnum::Fit | FButtonEnum::SameLine))
				{
					std::ifstream fStream(F::Configs.m_sCorePath + "Players.json", std::ios_base::app);
					if (fStream.is_open())
					{
						std::string sString;
						{
							std::string line;
							while (std::getline(fStream, line))
								sString += line + "\n";
							if (!sString.empty())
								sString.pop_back();
						}
						fStream.close();

						SDK::SetClipboard(sString);
						SDK::Output("Lightweight", "Copied playerlist to clipboard", INFO_COLOR, OUTPUT_CONSOLE | OUTPUT_TOAST | OUTPUT_MENU | OUTPUT_DEBUG, ICON_MD_INFO);
					}
				}

				{
					static std::vector<PriorityLabel_t> vTags = {};
					static std::unordered_map<uint32_t, std::vector<int>> mPlayerTags = {};
					static std::unordered_map<uint32_t, std::string> mPlayerAliases = {};
					static std::unordered_map<int, int> mAs = {};

					if (FButton("Import", FButtonEnum::Fit | FButtonEnum::SameLine))
					{
						try
						{
							boost::property_tree::ptree tRead;
							std::stringstream ssStream;
							ssStream << SDK::GetClipboard();
							read_json(ssStream, tRead);

							mPlayerTags.clear();
							mPlayerAliases.clear();
							mAs.clear();
							vTags = {
								{ "Default", { 200, 200, 200, 255 }, 0, false, false, true },
								{ "Ignored", { 200, 200, 200, 255 }, -1, false, true, true },
								{ "Cheater", { 255, 100, 100, 255 }, 1, false, true, true },
								{ "Friend", { 100, 255, 100, 255 }, 0, true, false, true },
								{ "Party", { 100, 100, 255, 255 }, 0, true, false, true },
								{ "F2P", { 255, 255, 255, 255 }, 0, true, false, true }
							};

							if (auto tSub = tRead.get_child_optional("Config"))
							{
								for (auto& [sName, tChild] : *tSub)
								{
									PriorityLabel_t tTag = {};
									F::Configs.LoadJson(tChild, "Name", tTag.m_sName);
									F::Configs.LoadJson(tChild, "Color", tTag.m_tColor);
									F::Configs.LoadJson(tChild, "Priority", tTag.m_iPriority);
									F::Configs.LoadJson(tChild, "Label", tTag.m_bLabel);

									int iID = F::PlayerUtils.TagToIndex(std::stoi(sName));
									if (iID > -1 && iID < vTags.size())
									{
										vTags[iID].m_sName = tTag.m_sName;
										vTags[iID].m_tColor = tTag.m_tColor;
										vTags[iID].m_iPriority = tTag.m_iPriority;
										vTags[iID].m_bLabel = tTag.m_bLabel;
									}
									else
										vTags.push_back(tTag);
								}
							}

							if (auto tSub = tRead.get_child_optional("Tags"))
							{
								for (auto& [sName, tChild] : *tSub)
								{
									uint32_t uAccountID = std::stoul(sName);
									for (auto& tTag : tChild | std::views::values)
									{
										const std::string& sTag = tTag.data();

										int iID = F::PlayerUtils.TagToIndex(std::stoi(sTag));
										auto pTag = F::PlayerUtils.GetTag(iID);
										if (!pTag || !pTag->m_bAssignable)
											continue;

										if (!F::PlayerUtils.HasTag(uAccountID, iID, mPlayerTags))
											F::PlayerUtils.AddTag(uAccountID, iID, false, "", mPlayerTags);
									}
								}
							}

							if (auto tSub = tRead.get_child_optional("Aliases"))
							{
								for (auto& [sName, tAlias] : *tSub)
								{
									uint32_t uAccountID = std::stoul(sName);
									const std::string& sAlias = tAlias.data();

									if (!sAlias.empty())
										mPlayerAliases[uAccountID] = sAlias;
								}
							}

							for (int i = 0; i < vTags.size(); i++)
							{
								if (vTags[i].m_bAssignable)
								{
									if (F::PlayerUtils.IndexToTag(i) <= 0)
										mAs[i] = i;
									else
										mAs[i] = -1;
								}
							}
							OpenPopup("ImportPlayerlist");
						}
						catch (...)
						{
							SDK::Output("Lightweight", "Failed to import playerlist", ERROR_COLOR, OUTPUT_CONSOLE | OUTPUT_TOAST | OUTPUT_MENU | OUTPUT_DEBUG, ICON_MD_CANCEL);
						}
					}

					SetNextWindowSize({ H::Draw.Scale(300), 0 });
					if (FBeginPopupModal("ImportPlayerlist"))
					{
						FText("Import");
						FText("As", {}, FTextEnum::Right | FTextEnum::SameLine);

						for (int i = 0; i < vTags.size(); i++)
						{
							if (!vTags[i].m_bAssignable)
								continue;

							auto& iIDTo = mAs[i];

							ImVec2 vOriginalPos = GetCursorPos();
							PushStyleColor(ImGuiCol_Text, ColorByteToInt(vTags[i].m_tColor));
							SetCursorPos(vOriginalPos + ImVec2(H::Draw.Scale(8), H::Draw.Scale(5)));
							FText(vTags[i].m_sName.c_str());
							PopStyleColor();
							SetCursorPos(vOriginalPos - ImVec2(0, H::Draw.Scale(8))); DebugDummy({ GetWindowWidth() - GetStyle().WindowPadding.x * 2, H::Draw.Scale(32) });

							std::vector<const char*> vEntries = { "None" };
							std::vector<int> vValues = { 0 };
							for (int i = 0; i < F::PlayerUtils.m_vTags.size(); i++)
							{
								if (F::PlayerUtils.m_vTags[i].m_bAssignable)
								{
									vEntries.push_back(F::PlayerUtils.m_vTags[i].m_sName.c_str());
									vValues.push_back(i + 1);
								}
							}
							PushTransparent(iIDTo == -1);
							{
								int iTo = iIDTo + 1;
								FDropdown(std::format("##{}", i).c_str(), &iTo, vEntries, vValues, FSliderEnum::Right);
								iIDTo = iTo - 1;
							}
							PopTransparent();
						}

						if (FButton("Import", FButtonEnum::Left))
						{
							for (auto& [uAccountID, vTags] : mPlayerTags)
							{
								for (auto& iTag : vTags)
								{
									int iID = mAs.contains(iTag) ? mAs[iTag] : -1;
									if (iID != -1 && !F::PlayerUtils.HasTag(uAccountID, iID))
										F::PlayerUtils.AddTag(uAccountID, iID, false);
								}
							}
							for (auto& [uAccountID, sAlias] : mPlayerAliases)
							{
								if (!F::PlayerUtils.m_mPlayerAliases.contains(uAccountID))
									F::PlayerUtils.m_mPlayerAliases[uAccountID] = sAlias;
							}

							F::PlayerUtils.m_bSave = true;
							SDK::Output("Lightweight", "Imported playerlist", INFO_COLOR, OUTPUT_CONSOLE | OUTPUT_TOAST | OUTPUT_MENU | OUTPUT_DEBUG, ICON_MD_INFO);

							CloseCurrentPopup();
						}
						if (FButton("Cancel", FButtonEnum::Right | FButtonEnum::SameLine))
							CloseCurrentPopup();

						EndPopup();
					}
				}

				if (FButton("Backup", FButtonEnum::Fit | FButtonEnum::SameLine))
				{
					try
					{
						int iBackupCount = 0;
						for (auto& tEntry : std::filesystem::directory_iterator(F::Configs.m_sCorePath))
						{
							if (!tEntry.is_regular_file() || tEntry.path().extension() != F::Configs.m_sConfigExtension)
								continue;

							std::string sConfigName = tEntry.path().filename().string();
							sConfigName.erase(sConfigName.end() - F::Configs.m_sConfigExtension.size(), sConfigName.end());
							if (sConfigName.find("Backup") != std::string::npos)
								iBackupCount++;
						}
						std::filesystem::copy(
							F::Configs.m_sCorePath + "Players.json",
							F::Configs.m_sCorePath + std::format("Backup{}.json", iBackupCount + 1),
							std::filesystem::copy_options::overwrite_existing
						);
						SDK::Output("Lightweight", "Saved backup playerlist", INFO_COLOR, OUTPUT_CONSOLE | OUTPUT_TOAST | OUTPUT_MENU | OUTPUT_DEBUG, ICON_MD_INFO);
					}
					catch (...)
					{
						SDK::Output("Lightweight", "Failed to backup playerlist", ERROR_COLOR, OUTPUT_CONSOLE | OUTPUT_TOAST | OUTPUT_MENU | OUTPUT_DEBUG, ICON_MD_CANCEL);
					}
				}
			}
			PopDisabled();
		}
		break;
	}
	case 1:
	{
		if (BeginTable("ConfigSettingsTable", 2))
		{
			TableNextColumn();
			{
				if (Section("Logging"))
				{
					FDropdown(Vars::Logging::Logs);
					FDropdown(Vars::Logging::NotificationPosition);
					FSlider(Vars::Logging::NotificationTime);
					FSlider(Vars::Logging::MaxNotifications);
				} EndSection();
				if (Section("Cheat Detection"))
				{
					FDropdown(Vars::CheatDetection::Methods);
					PushTransparent(!Vars::CheatDetection::DetectionsRequired.Value);
					{
						FSlider(Vars::CheatDetection::DetectionsRequired);
					}
					PopTransparent();
					PushTransparent(!(Vars::CheatDetection::Methods.Value & Vars::CheatDetection::MethodsEnum::PacketChoking));
					{
						FSlider(Vars::CheatDetection::MinChoking);
					}
					PopTransparent();
					PushTransparent(!(Vars::CheatDetection::Methods.Value & Vars::CheatDetection::MethodsEnum::AimFlicking));
					{
						FSlider(Vars::CheatDetection::MinFlick, FSliderEnum::Left);
						FSlider(Vars::CheatDetection::MaxNoise, FSliderEnum::Right);
					}
					PopTransparent();
				} EndSection();
			}
			TableNextColumn();
			{
				if (Section("Log options"))
				{
					PushTransparent(!(Vars::Logging::Logs.Value & Vars::Logging::LogsEnum::VoteStart));
					{
						FDropdown(Vars::Logging::VoteStart::LogTo);
					}
					PopTransparent();
					PushTransparent(!(Vars::Logging::Logs.Value & Vars::Logging::LogsEnum::VoteCast));
					{
						FDropdown(Vars::Logging::VoteCast::LogTo);
					}
					PopTransparent();
					PushTransparent(!(Vars::Logging::Logs.Value & Vars::Logging::LogsEnum::ClassChanges));
					{
						FDropdown(Vars::Logging::ClassChange::LogTo);
					}
					PopTransparent();
					PushTransparent(!(Vars::Logging::Logs.Value & Vars::Logging::LogsEnum::Damage));
					{
						FDropdown(Vars::Logging::Damage::LogTo);
					}
					PopTransparent();
					PushTransparent(!(Vars::Logging::Logs.Value & Vars::Logging::LogsEnum::CheatDetection));
					{
						FDropdown(Vars::Logging::CheatDetection::LogTo);
					}
					PopTransparent();
					PushTransparent(!(Vars::Logging::Logs.Value & Vars::Logging::LogsEnum::Tags));
					{
						FDropdown(Vars::Logging::Tags::LogTo);
					}
					PopTransparent();
					PushTransparent(!(Vars::Logging::Logs.Value & Vars::Logging::LogsEnum::Aliases));
					{
						FDropdown(Vars::Logging::Aliases::LogTo);
					}
					PopTransparent();
					PushTransparent(!(Vars::Logging::Logs.Value & Vars::Logging::LogsEnum::Resolver));
					{
						FDropdown(Vars::Logging::Resolver::LogTo);
					}
					PopTransparent();
				} EndSection();
			}
			EndTable();
		}
		break;
	}
	case 2:
	{
		if (Section("##Output", false, GetWindowHeight() - GetStyle().WindowPadding.y * 2))
		{
			bool bClear = false;

			for (auto& tOutput : m_vOutput)
			{
				ImVec2 vOriginalPos = GetCursorPos();
				size_t iLines = 1;

				float flWidth = GetWindowWidth() - GetStyle().WindowPadding.x * 2;
				if (!tOutput.m_sFunction.empty())
				{
					float flTitleWidth = 0.f;

					auto vWrapped = WrapText(tOutput.m_sFunction, flWidth);
					if (!vWrapped.empty())
					{
						PushStyleColor(ImGuiCol_Text, ColorByteToInt(tOutput.tAccent));

						for (auto& sText : vWrapped)
							FText(sText.c_str());
						iLines = vWrapped.size();
						flTitleWidth = FCalcTextSize(vWrapped.back().c_str()).x + H::Draw.Scale(4);

						PopStyleColor();
					}

					vWrapped = WrapText(tOutput.m_sLog, { int(flWidth - flTitleWidth), int(flWidth) });
					if (!vWrapped.empty())
					{
						SameLine(flTitleWidth + GetStyle().WindowPadding.x);
						for (auto& sText : vWrapped)
							FText(sText.c_str());
						iLines += vWrapped.size() - 1;
					}
				}
				else
				{
					PushStyleColor(ImGuiCol_Text, ColorByteToInt(tOutput.tAccent));

					auto vWrapped = WrapText(tOutput.m_sLog, flWidth);
					for (auto& sText : vWrapped)
						FText(sText.c_str());
					iLines = vWrapped.size();

					PopStyleColor();
				}

				SetCursorPos(vOriginalPos); DebugDummy({ flWidth, H::Draw.Scale(13) * iLines + GetStyle().WindowPadding.y });

				if (IsItemHovered() && IsMouseReleased(ImGuiMouseButton_Right))
					OpenPopup(std::format("Output{}", tOutput.m_iID).c_str());
				if (FBeginPopup(std::format("Output{}", tOutput.m_iID).c_str()))
				{
					PushStyleVar(ImGuiStyleVar_ItemSpacing, { H::Draw.Scale(8), H::Draw.Scale(8) });

					if (FSelectable("Copy"))
						SDK::SetClipboard(std::format("{}{}{}", tOutput.m_sFunction, tOutput.m_sFunction != "" ? " " : "", tOutput.m_sLog));
					if (FSelectable("Clear"))
						bClear = true;

					PopStyleVar();
					EndPopup();
				}
			}

			if (bClear)
				m_vOutput.clear();
		} EndSection();
		break;
	}
	}
}

void CMenu::MenuSettings(int iTab)
{
	using namespace ImGui;

	switch (iTab)
	{
	case 0:
	{
		if (BeginTable("ConfigSettingsTable", 2))
		{

			auto fDrawConfigs = [](std::string& sStaticName, bool bVisual = false)
			{
				auto& sPath = !bVisual ? F::Configs.m_sConfigPath : F::Configs.m_sVisualsPath;
				auto& sConfig = !bVisual ? F::Configs.m_sCurrentConfig : F::Configs.m_sCurrentVisuals;
				auto sType = !bVisual ? "Config" : "Visual";
				bool bNoSave = GetAsyncKeyState(VK_SHIFT) & 0x8000;

				FSDropdown("Name", &sStaticName, {}, FSDropdownEnum::AutoUpdate, -H::Draw.Unscale(FCalcTextSize("CREATE").x + H::Draw.Scale(40)) - 44);
				PushDisabled(sStaticName.empty());
				{
					if (FButton("Create", FButtonEnum::Fit | FButtonEnum::SameLine, { 0, 40 }))
					{
						if (!std::filesystem::exists(sPath + sStaticName))
						{
							if (!bVisual)
								F::Configs.SaveConfig(sStaticName);
							else
								F::Configs.SaveVisual(sStaticName);
						}
						sStaticName.clear();
					}
				}
				PopDisabled();

				if (FButton(ICON_MD_FOLDER, FButtonEnum::Fit | FButtonEnum::SameLine, { 40, 40 }, 0, F::Render.IconFont))
					ShellExecuteA(NULL, NULL, sPath.c_str(), NULL, NULL, SW_SHOWNORMAL);

				pRowSizes->clear();

				std::vector<std::pair<std::filesystem::directory_entry, std::string>> vConfigs = {};
				bool bDefaultFound = false;
				for (auto& tEntry : std::filesystem::directory_iterator(sPath))
				{
					if (!tEntry.is_regular_file() || tEntry.path().extension() != F::Configs.m_sConfigExtension)
						continue;

					std::string sName = tEntry.path().filename().string();
					sName.erase(sName.end() - F::Configs.m_sConfigExtension.size(), sName.end());
					if (FNV1A::Hash32(sName.c_str()) == FNV1A::Hash32Const("default"))
						bDefaultFound = true;

					vConfigs.emplace_back(tEntry, sName);
				}
				if (!bVisual)
				{
					if (!bDefaultFound)
						F::Configs.SaveConfig("default");
					std::sort(vConfigs.begin(), vConfigs.end(), [&](const auto& a, const auto& b) -> bool
					{
						if (FNV1A::Hash32(a.second.c_str()) == FNV1A::Hash32Const("default"))
							return true;
						if (FNV1A::Hash32(b.second.c_str()) == FNV1A::Hash32Const("default"))
							return false;

						return a.second < b.second;
					});
				}

				for (auto& [entry, sConfigName] : vConfigs)
				{
					bool bCurrentConfig = FNV1A::Hash32(sConfigName.c_str()) == FNV1A::Hash32(sConfig.c_str());
					ImVec2 vOriginalPos = GetCursorPos();

					SetCursorPos(vOriginalPos + ImVec2(H::Draw.Scale(2), H::Draw.Scale(9)));
					bool bLoad = IconButton(bCurrentConfig ? ICON_MD_REFRESH : ICON_MD_DOWNLOAD);
					FTooltip(ICON_MD_ADD ICON_MD_FILE_UPLOAD_OFF, bNoSave && IsItemHovered(), 300.f, F::Render.IconFont);

					SetCursorPos({ H::Draw.Scale(43), vOriginalPos.y + H::Draw.Scale(14) });
					TextColored(bCurrentConfig ? F::Render.Active.Value : F::Render.Inactive.Value, TruncateText(sConfigName, GetWindowWidth() - GetStyle().WindowPadding.x * 2 - H::Draw.Scale(80)).c_str());

					int iOffset = 9;
					SetCursorPos({ GetWindowWidth() - H::Draw.Scale(iOffset += 25), vOriginalPos.y + H::Draw.Scale(9) });
					bool bDelete = IconButton(ICON_MD_DELETE);

					SetCursorPos({ GetWindowWidth() - H::Draw.Scale(iOffset += 25), vOriginalPos.y + H::Draw.Scale(9) });
					bool bSave = IconButton(ICON_MD_SAVE);
					FTooltip(ICON_MD_ADD ICON_MD_FILE_DOWNLOAD_OFF, bNoSave && IsItemHovered(), 300.f, F::Render.IconFont);

					if (bLoad)
					{
						if (!bVisual)
							F::Configs.LoadConfig(sConfigName);
						else
							F::Configs.LoadVisual(sConfigName);
					}
					else if (bSave)
					{
						if (!bCurrentConfig || !bVisual && !F::Configs.m_sCurrentVisuals.empty())
							OpenPopup(std::format("Save{}{}", sType, sConfigName).c_str());
						else if (!bVisual)
							F::Configs.SaveConfig(sConfigName);
						else
							F::Configs.SaveVisual(sConfigName);
					}
					else if (bDelete)
						OpenPopup(std::format("Remove{}{}", sType, sConfigName).c_str());

					if (FBeginPopupModal(std::format("Save{}{}", sType, sConfigName).c_str()))
					{
						FText(std::format("Do you really want to override '{}'?", sConfigName).c_str());

						if (FButton("Yes, override", FButtonEnum::Left))
						{
							if (!bVisual)
								F::Configs.SaveConfig(sConfigName);
							else
								F::Configs.SaveVisual(sConfigName);
							CloseCurrentPopup();
						}
						if (FButton("No", FButtonEnum::Right | FButtonEnum::SameLine))
							CloseCurrentPopup();

						EndPopup();
					}
					else if (FBeginPopupModal(std::format("Remove{}{}", sType, sConfigName).c_str()))
					{
						FText(std::format("Do you really want to remove '{}'?", sConfigName).c_str());

						PushDisabled(!bVisual && FNV1A::Hash32(sConfigName.c_str()) == FNV1A::Hash32Const("default"));
						{
							if (FButton("Yes, delete", FButtonEnum::Fit))
							{
								if (!bVisual)
									F::Configs.DeleteConfig(sConfigName);
								else
									F::Configs.DeleteVisual(sConfigName);
								CloseCurrentPopup();
							}
						}
						PopDisabled();
						if (FButton("Yes, reset", FButtonEnum::Fit | FButtonEnum::SameLine))
						{
							if (!bVisual)
								F::Configs.ResetConfig(sConfigName);
							else
								F::Configs.ResetVisual(sConfigName);
							CloseCurrentPopup();
						}
						if (FButton("No", FButtonEnum::Fit | FButtonEnum::SameLine))
							CloseCurrentPopup();

						EndPopup();
					}

					SetCursorPos(vOriginalPos); DebugDummy({ 0, H::Draw.Scale(28) });
				}
				DebugDummy({ 0, H::Draw.Scale(7) });
			};

			TableNextColumn();
			if (Section("Config"))
			{
				static std::string sStaticName;

				fDrawConfigs(sStaticName);
			} EndSection();
			PushStyleColor(ImGuiCol_Text, F::Render.Inactive.Value);
			SetCursorPosX(GetCursorPosX() + GetStyle().WindowPadding.x);
			FText("Built @ " __DATE__ ", " __TIME__ ", " __CONFIGURATION__);
			PopStyleColor();

			TableNextColumn();
			if (Section("Visuals"))
			{
				static std::string sStaticName;

				fDrawConfigs(sStaticName, true);
			} EndSection();

			EndTable();
		}
		break;
	}
	case 1:
	{
		if (Section("Settings", 8))
		{
			auto vTable = WidgetTable(3, H::Draw.Scale(16));

			if (BeginWidgetTable(0, vTable))
			{
				FToggle(Vars::Menu::BindWindow);
			} EndChild();

			if (BeginWidgetTable(1, vTable))
			{
				FToggle(Vars::Menu::BindWindowTitle);
			} EndChild();

			if (BeginWidgetTable(2, vTable))
			{
				FToggle(Vars::Menu::MenuShowsBinds);
			} EndChild();
		} EndSection();
		if (Section("Binds"))
		{
			static int iBind = DEFAULT_BIND;
			static Bind_t tBind = {};

			static int bParent = false;
			if (bParent)
				SetMouseCursor(ImGuiMouseCursor_Hand);

			auto vTable = WidgetTable(2, H::Draw.Scale(96));

			if (BeginWidgetTable(0, vTable))
			{
				FSDropdown("Name", &tBind.m_sName, {}, FDropdownEnum::Left | FSDropdownEnum::AutoUpdate);
				{
					auto sParent = bParent ? "..." : tBind.m_iParent != DEFAULT_BIND && tBind.m_iParent < F::Binds.m_vBinds.size() ? F::Binds.m_vBinds[tBind.m_iParent].m_sName : "None";
					if (FButton(std::format("Parent: {}", sParent).c_str(), FButtonEnum::Right | FButtonEnum::SameLine | FButtonEnum::NoUpper, { 0, 40 }))
						bParent = 2;
				}
				FDropdown("Type", &tBind.m_iType, { "Key", "Class", "Weapon type", "Item slot", "Misc" }, {}, FDropdownEnum::Left);
				switch (tBind.m_iType)
				{
				case BindEnum::Class: FDropdown("Class", &tBind.m_iInfo, { "Scout", "Soldier", "Pyro", "Demoman", "Heavy", "Engineer", "Medic", "Sniper", "Spy" }, {}, FDropdownEnum::Right); break;
				case BindEnum::WeaponType: FDropdown("Weapon type", &tBind.m_iInfo, { "Hitscan", "Projectile", "Melee", "Throwable" }, {}, FDropdownEnum::Right); break;
				case BindEnum::ItemSlot: FDropdown("Item slot", &tBind.m_iInfo, { "1", "2", "3", "4", "5", "6", "7", "8", "9" }, {}, FDropdownEnum::Right); break;
				case BindEnum::Misc: FDropdown("Misc", &tBind.m_iInfo, { "Spectated", "Spectated 1st", "Spectated 3rd", "##Divider", "Zoomed", "Aiming" }, {}, FDropdownEnum::Right); break;
				}
			} EndChild();

			if (BeginWidgetTable(1, vTable))
			{
				int iNot = tBind.m_bNot;
				FDropdown("While", &iNot, { "Active", "Not active" }, {}, FDropdownEnum::Left);
				tBind.m_bNot = iNot;
				FDropdown("Visibility", &tBind.m_iVisibility, { "Always", "While active", "Hidden" }, {}, FDropdownEnum::Right);
				if (tBind.m_iType == 0)
					FKeybind("Key", tBind, FKeybindEnum::Left);

				bool bCreate = false, bClear = false, bParent = true;
				if (tBind.m_iParent != DEFAULT_BIND)
					bParent = F::Binds.m_vBinds.size() > tBind.m_iParent;

				SetCursorPos({ GetWindowWidth() - H::Draw.Scale(96), H::Draw.Scale(48) });
				PushDisabled(!bParent || !(tBind.m_iType == BindEnum::Key ? tBind.m_iKey || tBind.m_iInfo == BindEnum::KeyEnum::Always : true));
				{
					bool bMatch = iBind != DEFAULT_BIND && F::Binds.m_vBinds.size() > iBind;
					bCreate = FButton(bMatch ? ICON_MD_SETTINGS : ICON_MD_ADD, FButtonEnum::None, { 40, 40 }, 0, F::Render.IconFont);
				}
				PopDisabled();

				SetCursorPos({ GetWindowWidth() - H::Draw.Scale(48), H::Draw.Scale(48) });
				bClear = FButton(ICON_MD_CLEAR, FButtonEnum::None, { 40, 40 }, 0, F::Render.IconFont);

				if (bCreate)
					F::Binds.AddBind(iBind, tBind);
				if (bCreate || bClear)
				{
					iBind = DEFAULT_BIND;
					tBind = {};
				}
			} EndChild();

			PushStyleColor(ImGuiCol_Text, F::Render.Inactive.Value);
			SetCursorPos({ H::Draw.Scale(13), H::Draw.Scale(128) });
			FText("Binds");
			SetCursorPosY(GetCursorPosY() - H::Draw.Scale(5));
			PopStyleColor();

			auto fNumberToIndex = [](int iNumber, int iLayer)
			{
				int iIndex = -1, i = -1;

				std::unordered_mapset<int> mBinds = {};
				std::function<void(int)> fGetBinds = [&](int iParent)
				{
					for (int _iBind = 0; _iBind < F::Binds.m_vBinds.size(); _iBind++)
					{
						auto& _tBind = F::Binds.m_vBinds[_iBind];
						if (iParent != _tBind.m_iParent || mBinds.contains(_iBind))
							continue;

						mBinds[_iBind];

						i++;
						if (iIndex == -1 && iParent == iLayer && iNumber <= i)
							iIndex = _iBind;
						fGetBinds(_iBind);
					}
				};
				fGetBinds(DEFAULT_BIND);

				return iIndex;
			};
			auto fPositionToIndex = [&](ImVec2 vPos, int iLayer = DEFAULT_BIND)
			{
				int iIndex = floorf((vPos.y - GetCursorPosY() - H::Draw.Scale(4)) / H::Draw.Scale(36));
				iIndex = std::clamp(iIndex, 0, int(F::Binds.m_vBinds.size() - 1));
				iIndex = fNumberToIndex(iIndex, iLayer);
				return iIndex;
			};

			static int iDragging = -1, iLayer = DEFAULT_BIND;
			if (!IsMouseDown(ImGuiMouseButton_Left))
				iDragging = -1;
			else if (iDragging != -1)
			{
				int iTo = fPositionToIndex(GetMousePos() - GetDrawPos(), iLayer);
				if (iTo != -1 && iDragging != iTo)
				{
					F::Binds.Move(iDragging, iTo);
					if (iBind == iDragging)
						iBind = iTo;
					else if (iBind < iDragging && iBind >= iTo)
						iBind++;
					else if (iBind > iDragging && iBind <= iTo)
						iBind--;
					iDragging = iTo;
				}
			}

			std::unordered_mapset<int> mBinds = {};
			std::function<void(int, int)> fGetBinds = [&](int iParent, int x)
			{
				for (int _iBind = 0; _iBind < F::Binds.m_vBinds.size(); _iBind++)
				{
					auto& _tBind = F::Binds.m_vBinds[_iBind];
					if (iParent != DEFAULT_BIND - 1 && iParent != _tBind.m_iParent || mBinds.contains(_iBind))
						continue;

					mBinds[_iBind];

					std::string sType; std::string sInfo;
					switch (_tBind.m_iType)
					{
					case BindEnum::Key:
						switch (_tBind.m_iInfo)
						{
						case BindEnum::KeyEnum::Hold: { sType = "hold"; break; }
						case BindEnum::KeyEnum::Toggle: { sType = "toggle"; break; }
						case BindEnum::KeyEnum::DoubleClick: { sType = "double"; break; }
						case BindEnum::KeyEnum::Always: { sType = "always"; break; }
						}
						sInfo = U::KeyHandler.String(_tBind.m_iKey);
						break;
					case BindEnum::Class:
						sType = "class";
						switch (_tBind.m_iInfo)
						{
						case BindEnum::ClassEnum::Scout: { sInfo = "scout"; break; }
						case BindEnum::ClassEnum::Soldier: { sInfo = "soldier"; break; }
						case BindEnum::ClassEnum::Pyro: { sInfo = "pyro"; break; }
						case BindEnum::ClassEnum::Demoman: { sInfo = "demoman"; break; }
						case BindEnum::ClassEnum::Heavy: { sInfo = "heavy"; break; }
						case BindEnum::ClassEnum::Engineer: { sInfo = "engineer"; break; }
						case BindEnum::ClassEnum::Medic: { sInfo = "medic"; break; }
						case BindEnum::ClassEnum::Sniper: { sInfo = "sniper"; break; }
						case BindEnum::ClassEnum::Spy: { sInfo = "spy"; break; }
						}
						break;
					case BindEnum::WeaponType:
						sType = "weapon";
						switch (_tBind.m_iInfo)
						{
						case BindEnum::WeaponTypeEnum::Hitscan: { sInfo = "hitscan"; break; }
						case BindEnum::WeaponTypeEnum::Projectile: { sInfo = "projectile"; break; }
						case BindEnum::WeaponTypeEnum::Melee: { sInfo = "melee"; break; }
						case BindEnum::WeaponTypeEnum::Throwable: { sInfo = "throwable"; break; }
						}
						break;
					case BindEnum::ItemSlot:
						sType = "slot";
						sInfo = std::format("{}", _tBind.m_iInfo + 1);
						break;
					case BindEnum::Misc:
						switch (_tBind.m_iInfo)
						{
						case BindEnum::MiscEnum::Spectated:
						case BindEnum::MiscEnum::SpectatedFirst:
						case BindEnum::MiscEnum::SpectatedThird:
							sType = "spectated";
							switch (_tBind.m_iInfo)
							{
							case BindEnum::MiscEnum::Spectated: { sInfo = "any"; break; }
							case BindEnum::MiscEnum::SpectatedFirst: { sInfo = "1st"; break; }
							case BindEnum::MiscEnum::SpectatedThird: { sInfo = "3rd"; break; }
							}
							break;
						case BindEnum::MiscEnum::Zoomed:
						case BindEnum::MiscEnum::Aiming:
							sType = "cond";
							switch (_tBind.m_iInfo)
							{
							case BindEnum::MiscEnum::Zoomed: { sInfo = "zoomed"; break; }
							case BindEnum::MiscEnum::Aiming: { sInfo = "aiming"; break; }
							}
							break;
						}
						break;
					}
					if (_tBind.m_bNot && (_tBind.m_iType != BindEnum::Key || _tBind.m_iInfo == BindEnum::KeyEnum::Hold))
						sType = std::format("not {}", sType);

					ImVec2 vOriginalPos = { H::Draw.Scale(8) + H::Draw.Scale(28) * std::min(x, 3), GetCursorPosY() + H::Draw.Scale(8) };

					float flWidth = GetWindowWidth() - GetStyle().WindowPadding.x * 2 - H::Draw.Scale(28) * std::min(x, 3);
					float flHeight = H::Draw.Scale(28);
					ImVec2 vDrawPos = GetDrawPos() + vOriginalPos;
					if (iBind != _iBind)
						GetWindowDrawList()->AddRectFilled(vDrawPos, vDrawPos + ImVec2(flWidth, flHeight), F::Render.Background1p5, H::Draw.Scale(4));
					else
					{
						ImColor tColor = F::Render.Background1p5L;
						GetWindowDrawList()->AddRectFilled(vDrawPos, vDrawPos + ImVec2(flWidth, flHeight), tColor, H::Draw.Scale(4));

						tColor = ColorByteToFloat((ColorFloatToByte(F::Render.Background1p5)).Lerp({ 127, 127, 127 }, 1.f / 9, LerpEnum::NoAlpha));
						float flInset = H::Draw.Scale(0.5f) - 0.5f;
						GetWindowDrawList()->AddRect(vDrawPos + ImVec2(flInset, flInset), vDrawPos + ImVec2(flWidth - flInset, flHeight - flInset), tColor, H::Draw.Scale(4), ImDrawFlags_None, H::Draw.Scale());
					}

					if (x > 3)
					{
						auto sText = std::format("-> {}", x);
						SetCursorPos(vOriginalPos + ImVec2(-FCalcTextSize(sText.c_str()).x - H::Draw.Scale(10), H::Draw.Scale(7)));
						PushStyleColor(ImGuiCol_Text, F::Render.Inactive.Value);
						FText(sText.c_str());
						PopStyleColor();
					}

					float flTextWidth = flWidth - H::Draw.Scale(127);
					PushTransparent(!F::Binds.WillBeEnabled(_iBind), true);

					SetCursorPos(vOriginalPos + ImVec2(H::Draw.Scale(9), H::Draw.Scale(7)));
					PushStyleColor(ImGuiCol_Text, _tBind.m_bActive ? F::Render.Accent.Value : F::Render.Active.Value);
					FText(TruncateText(_tBind.m_sName, flTextWidth * (1.f / 3) - H::Draw.Scale(20)).c_str());
					PopStyleColor();

					SetCursorPos(vOriginalPos + ImVec2(flTextWidth * (1.f / 3), H::Draw.Scale(7)));
					FText(sType.c_str());

					SetCursorPos(vOriginalPos + ImVec2(flTextWidth * (2.f / 3), H::Draw.Scale(7)));
					FText(sInfo.c_str());

					int iOffset = 1;

					SetCursorPos(vOriginalPos + ImVec2(flWidth - H::Draw.Scale(iOffset += 25), H::Draw.Scale(2)));
					bool bDelete = IconButton(ICON_MD_DELETE);

					SetCursorPos(vOriginalPos + ImVec2(flWidth - H::Draw.Scale(iOffset += 25), H::Draw.Scale(2)));
					if (IconButton(ICON_MD_EDIT))
						CurrentBind = CurrentBind != _iBind ? _iBind : DEFAULT_BIND;

					SetCursorPos(vOriginalPos + ImVec2(flWidth - H::Draw.Scale(iOffset += 25), H::Draw.Scale(2)));
					if (IconButton(!_tBind.m_bNot ? ICON_MD_CODE : ICON_MD_CODE_OFF))
						_tBind.m_bNot = !_tBind.m_bNot;

					PushTransparent(Transparent || _tBind.m_iVisibility == BindVisibilityEnum::Hidden, true);
					SetCursorPos(vOriginalPos + ImVec2(flWidth - H::Draw.Scale(iOffset += 25), H::Draw.Scale(2)));
					if (IconButton(_tBind.m_iVisibility == BindVisibilityEnum::Always ? ICON_MD_VISIBILITY : ICON_MD_VISIBILITY_OFF))
						_tBind.m_iVisibility = (_tBind.m_iVisibility + 1) % 3;
					PopTransparent(1, 1);

					SetCursorPos(vOriginalPos + ImVec2(flWidth - H::Draw.Scale(iOffset += 25), H::Draw.Scale(2)));
					if (IconButton(_tBind.m_bEnabled ? ICON_MD_TOGGLE_ON : ICON_MD_TOGGLE_OFF))
						_tBind.m_bEnabled = !_tBind.m_bEnabled;

					SetCursorPos(vOriginalPos);
					bool bClicked = Button(std::format("##{}", _iBind).c_str(), { flWidth, flHeight });
					bool bPopup = IsItemClicked(ImGuiMouseButton_Right);

					PopTransparent(1, 1);

					if (bClicked)
					{
						if (!bParent)
						{
							iBind = _iBind;
							tBind = _tBind;
						}
						else
						{
							bParent = false;
							tBind.m_iParent = _iBind;

							int _iBind2 = _iBind;
							Bind_t _tBind2;
							while (F::Binds.GetBind(_iBind2, &_tBind2))
							{
								if (_iBind2 == iBind)
									tBind.m_iParent = DEFAULT_BIND;
								_iBind2 = _tBind2.m_iParent;
							}
						}
					}
					else if (bPopup)
						OpenPopup(std::format("RightClicked{}", _iBind).c_str());
					else if (iDragging == -1 && IsItemHovered() && IsMouseDown(ImGuiMouseButton_Left))
						iDragging = _iBind, iLayer = iParent;
					else if (bDelete)
					{
						if (_tBind.m_vVars.size() <= 1 && !F::Binds.HasChildren(_iBind) || U::KeyHandler.Down(VK_SHIFT))
							F::Binds.RemoveBind(_iBind);
						else
							OpenPopup(std::format("DeleteBind{}", _iBind).c_str());
					}

					if (FBeginPopup(std::format("RightClicked{}", _iBind).c_str()))
					{
						PushStyleVar(ImGuiStyleVar_ItemSpacing, { H::Draw.Scale(8), 0 });

						{
							static std::string sInput = "";

							bool bEnter = FInputText("Name...", sInput, H::Draw.Scale(284), ImGuiInputTextFlags_EnterReturnsTrue);
							if (!IsItemFocused())
								sInput = _tBind.m_sName;
							if (bEnter)
								_tBind.m_sName = sInput;
						}

						FDropdown("Type", &_tBind.m_iType, { "Key", "Class", "Weapon type", "Item slot", "Misc" }, {}, FDropdownEnum::Left);
						switch (_tBind.m_iType)
						{
						case BindEnum::Class: FDropdown("Class", &_tBind.m_iInfo, { "Scout", "Soldier", "Pyro", "Demoman", "Heavy", "Engineer", "Medic", "Sniper", "Spy" }, {}, FDropdownEnum::Right); break;
						case BindEnum::WeaponType: FDropdown("Weapon type", &_tBind.m_iInfo, { "Hitscan", "Projectile", "Melee", "Throwable" }, {}, FDropdownEnum::Right); break;
						case BindEnum::ItemSlot: FDropdown("Item slot", &_tBind.m_iInfo, { "1", "2", "3", "4", "5", "6", "7", "8", "9" }, {}, FDropdownEnum::Right); break;
						case BindEnum::Misc: FDropdown("Misc", &_tBind.m_iInfo, { "Spectated", "Spectated 1st", "Spectated 3rd", "##Divider", "Zoomed", "Aiming" }, {}, FDropdownEnum::Right); break;
						}
						if (_tBind.m_iType == BindEnum::Key)
							FKeybind("Key", _tBind);

						PopStyleVar();
						EndPopup();
					}
					else if (FBeginPopupModal(std::format("DeleteBind{}", _iBind).c_str()))
					{
						FText(std::format("Do you really want to delete '{}'{}?", _tBind.m_sName, F::Binds.HasChildren(_iBind) ? " and all of its children" : "").c_str());

						if (FButton("Yes", FButtonEnum::Left))
						{
							F::Binds.RemoveBind(_iBind);
							CloseCurrentPopup();

							iBind = DEFAULT_BIND;
							tBind = {};
						}
						if (FButton("No", FButtonEnum::Right | FButtonEnum::SameLine))
							CloseCurrentPopup();

						EndPopup();
					}

					if (iParent != DEFAULT_BIND - 1)
						fGetBinds(_iBind, x + 1);
				}
			};
			fGetBinds(DEFAULT_BIND, 0);

			if (F::Binds.m_vBinds.size() > mBinds.size())
			{
				PushStyleColor(ImGuiCol_Text, F::Render.Inactive.Value);
				SetCursorPos({ H::Draw.Scale(13), GetCursorPosY() + H::Draw.Scale(5) });
				FText("Dangling");
				SetCursorPosY(GetCursorPosY() - H::Draw.Scale(5));
				PopStyleColor();

				fGetBinds(DEFAULT_BIND - 1, 0);
			}

			if (bParent == 2)
				bParent = 1;
			else if (bParent && IsMouseReleased(ImGuiMouseButton_Left))
			{
				bParent = false;
				tBind.m_iParent = DEFAULT_BIND;
			}
		} EndSection();
		break;
	}
	case 2:
	{
		static TextEditor tTextEditor;
		static std::string sCurrentMaterial;
		static bool bLockedMaterial;

		bool bTable = false;
		if (!sCurrentMaterial.empty())
			bTable = BeginTable("MaterialsTable", 2);
		{
			if (bTable)
			{
				TableSetupColumn("MaterialsTable1", ImGuiTableColumnFlags_WidthFixed, H::Draw.Scale(288));
				TableSetupColumn("MaterialsTable2", ImGuiTableColumnFlags_WidthFixed, GetWindowWidth());

				TableNextColumn();
			}

			if (Section("Manager"))
			{
				static std::string sStaticName;

				FSDropdown("Name", &sStaticName, {}, FSDropdownEnum::AutoUpdate, -H::Draw.Unscale(FCalcTextSize("CREATE").x + H::Draw.Scale(40)) - 44);
				PushDisabled(sStaticName.empty());
				{
					if (FButton("Create", FButtonEnum::Fit | FButtonEnum::SameLine, { 0, 40 }))
					{
						F::Materials.AddMaterial(sStaticName.c_str());
						sStaticName.clear();
					}
				}
				PopDisabled();

				if (FButton(ICON_MD_FOLDER, FButtonEnum::Fit | FButtonEnum::SameLine, { 40, 40 }, 0, F::Render.IconFont))
					ShellExecuteA(NULL, NULL, F::Configs.m_sMaterialsPath.c_str(), NULL, NULL, SW_SHOWNORMAL);

				std::vector<Material_t> vMaterials;
				for (auto& tMaterial : F::Materials.m_mMaterials | std::views::values)
					vMaterials.push_back(tMaterial);

				std::sort(vMaterials.begin(), vMaterials.end(), [&](const auto& a, const auto& b) -> bool
				{
					if (FNV1A::Hash32(a.m_sName.c_str()) == FNV1A::Hash32Const("None"))
						return true;
					if (FNV1A::Hash32(b.m_sName.c_str()) == FNV1A::Hash32Const("None"))
						return false;

					if (a.m_bLocked && !b.m_bLocked)
						return true;
					if (!a.m_bLocked && b.m_bLocked)
						return false;

					return a.m_sName < b.m_sName;
				});

				for (auto& tMaterial : vMaterials)
				{
					ImVec2 vOriginalPos = GetCursorPos();

					SetCursorPos({ H::Draw.Scale(17), vOriginalPos.y + H::Draw.Scale(14) });
					TextColored(tMaterial.m_bLocked ? F::Render.Inactive.Value : F::Render.Active.Value, TruncateText(tMaterial.m_sName, GetWindowWidth() - GetStyle().WindowPadding.x * 2 - H::Draw.Scale(56)).c_str());

					int iOffset = 9;
					if (!tMaterial.m_bLocked)
					{
						SetCursorPos({ GetWindowWidth() - H::Draw.Scale(iOffset += 25), vOriginalPos.y + H::Draw.Scale(9) });
						if (IconButton(ICON_MD_DELETE))
							OpenPopup(std::format("DeleteMat{}", tMaterial.m_sName).c_str());
						if (FBeginPopupModal(std::format("DeleteMat{}", tMaterial.m_sName).c_str()))
						{
							FText(std::format("Do you really want to delete '{}'?", tMaterial.m_sName).c_str());

							if (FButton("Yes", FButtonEnum::Left))
							{
								F::Materials.RemoveMaterial(tMaterial.m_sName.c_str());
								CloseCurrentPopup();
							}
							if (FButton("No", FButtonEnum::Right | FButtonEnum::SameLine))
								CloseCurrentPopup();

							EndPopup();
						}
					}

					SetCursorPos({ GetWindowWidth() - H::Draw.Scale(iOffset += 25), vOriginalPos.y + H::Draw.Scale(9) });
					if (IconButton(ICON_MD_EDIT))
					{
						sCurrentMaterial = tMaterial.m_sName;
						bLockedMaterial = tMaterial.m_bLocked;

						tTextEditor.SetText(F::Materials.GetVMT(FNV1A::Hash32(sCurrentMaterial.c_str())));
						tTextEditor.SetReadOnlyEnabled(bLockedMaterial);
					}

					SetCursorPos(vOriginalPos); DebugDummy({ 0, H::Draw.Scale(28) });
				}
				DebugDummy({ 0, H::Draw.Scale(7) });
			}
			else
				SetScrollY(0);
			EndSection();

			if (bTable)
			{
				TableNextColumn();
				if (sCurrentMaterial.length())
				{
					SetCursorPosY(GetScrollY() + GetStyle().WindowPadding.y);
					if (Section("Editor", 0, GetWindowHeight() - GetStyle().WindowPadding.y * 2, true))
					{
						if (!bLockedMaterial)
						{
							if (FButton("Save", FButtonEnum::Fit))
							{
								auto sText = tTextEditor.GetText();
								F::Materials.EditMaterial(sCurrentMaterial.c_str(), sText.c_str());
							}
							SameLine();
						}
						if (FButton("Close", FButtonEnum::Fit))
							sCurrentMaterial = "";
						SetCursorPosY(H::Draw.Scale(52));
						PushStyleColor(ImGuiCol_Text, F::Render.Inactive.Value);
						FText(std::format("{}: {}", bLockedMaterial ? "Viewing" : "Editing", sCurrentMaterial).c_str(), {}, FTextEnum::Right);
						PopStyleColor();

						DebugDummy({ 0, H::Draw.Scale(8) });

						tTextEditor.SetLanguage(TextEditor::Language::Cpp());
						TextEditor::Palette tPalette = {{
							F::Render.Active,
							F::Render.Active,
							F::Render.Active,
							F::Render.Active,
							F::Render.Accent,
							F::Render.Inactive,
							F::Render.Inactive,
							F::Render.Inactive,
							F::Render.Inactive,
							F::Render.Inactive,
							F::Render.Background1,
							F::Render.Active,
							ImColor(F::Render.Inactive.Value.x, F::Render.Inactive.Value.y, F::Render.Inactive.Value.z, 0.5f),
							ImColor(F::Render.Inactive.Value.x, F::Render.Inactive.Value.y, F::Render.Inactive.Value.z, 0.1f),
							IM_COL32( 70,  70,  70, 255),
							IM_COL32(140, 140, 140, 255),
							IM_COL32(246, 222,  36, 255),
							IM_COL32( 66, 120, 198, 255),
							IM_COL32(213,  96, 213, 255),
							IM_COL32(198,   8,  32, 255),
							F::Render.Inactive,
							F::Render.Active,
						}};
						tTextEditor.SetPalette(tPalette);

						PushFont(F::Render.FontMono);
						PushStyleVar(ImGuiStyleVar_ChildBorderSize, H::Draw.Scale(1));
						ImVec2 vDrawPos = GetDrawPos() + GetCursorPos();
						tTextEditor.Render("TextEditor");
						ImVec2 vSize = GetItemRectSize();
						float flInset = H::Draw.Scale(0.5f) - 0.5f;
						GetWindowDrawList()->AddRect(vDrawPos + ImVec2(flInset, flInset), vDrawPos + ImVec2(vSize.x - flInset, vSize.y - flInset), F::Render.Background2, H::Draw.Scale(4), ImDrawFlags_None, H::Draw.Scale());
						PopStyleVar();
						PopFont();
					} EndSection();
				}

				EndTable();
			}
		}
		break;
	}
	case 3:
	{
		if (Section("Functions"))
		{
			if (FButton("Fullupdate", FButtonEnum::Left))
				I::EngineClient->ClientCmd_Unrestricted("cl_fullupdate");
			if (FButton("Retry", FButtonEnum::Right | FButtonEnum::SameLine))
				I::EngineClient->ClientCmd_Unrestricted("retry");
			if (FButton("Console", FButtonEnum::Left))
				I::EngineClient->ClientCmd_Unrestricted("toggleconsole");
			if (FButton("Reload materials", FButtonEnum::Right | FButtonEnum::SameLine) && F::Materials.m_bLoaded)
				F::Materials.ReloadMaterials();

			if (!I::EngineClient->IsConnected())
			{
				if (FButton("Unlock achievements", FButtonEnum::Left))
					OpenPopup("UnlockAchievements");
				if (FButton("Lock achievements", FButtonEnum::Right | FButtonEnum::SameLine))
					OpenPopup("LockAchievements");

				if (FBeginPopupModal("UnlockAchievements"))
				{
					FText("Do you really want to unlock all achievements?");

					if (FButton("Yes, unlock", FButtonEnum::Left))
					{
						F::Misc.UnlockAchievements();
						CloseCurrentPopup();
					}
					if (FButton("No", FButtonEnum::Right | FButtonEnum::SameLine))
						CloseCurrentPopup();

					EndPopup();
				}
				else if (FBeginPopupModal("LockAchievements"))
				{
					FText("Do you really want to lock all achievements?");

					if (FButton("Yes, lock", FButtonEnum::Left))
					{
						F::Misc.LockAchievements();
						CloseCurrentPopup();
					}
					if (FButton("No", FButtonEnum::Right | FButtonEnum::SameLine))
						CloseCurrentPopup();

					EndPopup();
				}
			}
		} EndSection();
		if (Section("Debug", 8))
		{
			FToggle(Vars::Debug::Info, FToggleEnum::Left);
			FToggle(Vars::Debug::Logging, FToggleEnum::Right);
			FToggle(Vars::Debug::Options, FToggleEnum::Left);
			FToggle(Vars::Debug::CrashLogging, FToggleEnum::Right);

#ifdef DEBUG_TRACES
			FToggle(Vars::Debug::VisualizeTraces, FToggleEnum::Left);
			FToggle(Vars::Debug::VisualizeTraceHits, FToggleEnum::Right);
#endif
		} EndSection();
		if (Vars::Debug::Options.Value && I::EngineClient->IsConnected())
		{
			if (Section("##Debug"))
			{
				FToggle(Vars::Debug::DrawHitboxes);

				if (FButton("Restore visuals", FButtonEnum::Left))
				{
					for (auto& tLine : G::LineStorage)
						tLine.m_flTime = I::GlobalVars->curtime + 60.f;
					for (auto& tPath : G::PathStorage)
						tPath.m_flTime = I::GlobalVars->curtime + 60.f;
					for (auto& tBox : G::BoxStorage)
						tBox.m_flTime = I::GlobalVars->curtime + 60.f;
					for (auto& tSphere : G::SphereStorage)
						tSphere.m_flTime = I::GlobalVars->curtime + 60.f;
					for (auto& tSwept : G::SweptStorage)
						tSwept.m_flTime = I::GlobalVars->curtime + 60.f;
					for (auto& tTriangle : G::TriangleStorage)
						tTriangle.m_flTime = I::GlobalVars->curtime + 60.f;
				}
				if (FButton("Clear visuals", FButtonEnum::Right | FButtonEnum::SameLine))
				{
					G::LineStorage.clear();
					G::PathStorage.clear();
					G::BoxStorage.clear();
					G::SphereStorage.clear();
					G::SweptStorage.clear();
					G::TriangleStorage.clear();
				}

				if (FButton("Restore lines", FButtonEnum::Left))
				{
					for (auto& tLine : G::LineStorage)
						tLine.m_flTime = I::GlobalVars->curtime + 60.f;
				}
				if (FButton("Clear lines", FButtonEnum::Right | FButtonEnum::SameLine))
				{
					G::LineStorage.clear();
				}

				if (FButton("Restore paths", FButtonEnum::Left))
				{
					for (auto& tPath : G::PathStorage)
						tPath.m_flTime = I::GlobalVars->curtime + 60.f;
				}
				if (FButton("Clear paths", FButtonEnum::Right | FButtonEnum::SameLine))
				{
					G::PathStorage.clear();
				}

				if (FButton("Restore boxes", FButtonEnum::Left))
				{
					for (auto& tBox : G::BoxStorage)
						tBox.m_flTime = I::GlobalVars->curtime + 60.f;
				}
				if (FButton("Clear boxes", FButtonEnum::Right | FButtonEnum::SameLine))
				{
					G::BoxStorage.clear();
				}

				if (FButton("Restore spheres", FButtonEnum::Left))
				{
					for (auto& tSphere : G::SphereStorage)
						tSphere.m_flTime = I::GlobalVars->curtime + 60.f;
				}
				if (FButton("Clear spheres", FButtonEnum::Right | FButtonEnum::SameLine))
				{
					G::SphereStorage.clear();
				}

				if (FButton("Restore swept", FButtonEnum::Left))
				{
					for (auto& tSwept : G::SweptStorage)
						tSwept.m_flTime = I::GlobalVars->curtime + 60.f;
				}
				if (FButton("Clear swept", FButtonEnum::Right | FButtonEnum::SameLine))
				{
					G::SweptStorage.clear();
				}

				if (FButton("Restore triangles", FButtonEnum::Left))
				{
					for (auto& tTriangle : G::TriangleStorage)
						tTriangle.m_flTime = I::GlobalVars->curtime + 60.f;
				}
				if (FButton("Clear triangles", FButtonEnum::Right | FButtonEnum::SameLine))
				{
					G::TriangleStorage.clear();
				}
			} EndSection();
		}

#ifdef WORLD_DEBUG
		if (Section("World"))
		{
			FDropdown(Vars::World::Faces, FDropdownEnum::Left);
			FDropdown(Vars::World::Draw, FDropdownEnum::Right);
			FSlider(Vars::World::Offset, FSliderEnum::Left);
			FSlider(Vars::World::Resize, FSliderEnum::Right);
			FColorPicker(Vars::World::BoxBrush, FColorPickerEnum::Left);
			FColorPicker(Vars::World::PlaneBrush, FColorPickerEnum::Right);
			FColorPicker(Vars::World::Displacement, FColorPickerEnum::Left);
			FColorPicker(Vars::World::Prop, FColorPickerEnum::Right);
			FColorPicker(Vars::World::Entity, FColorPickerEnum::Left);
		} EndSection();
#endif
#ifdef DEBUG_HOOKS
		if (Section("Hooks"))
		{
			auto SetAll = [](bool bEnable)
			{
				for (auto& pBase : G::Vars)
				{
					if (std::string(pBase->Name()).find("Vars::Hooks::") == std::string::npos)
						continue;

					switch (FNV1A::Hash32(pBase->Name()))
					{
					case FNV1A::Hash32Const("Vars::Hooks::Direct3DDevice9_Present"):
					case FNV1A::Hash32Const("Vars::Hooks::Direct3DDevice9_Reset"):
						break;
					default:
						pBase->As<bool>()->Map[DEFAULT_BIND] = bEnable;
					}
				}
			};
			if (FButton("Enable all", FButtonEnum::Left))
				SetAll(true);
			if (FButton("Disable all", FButtonEnum::Right | FButtonEnum::SameLine))
				SetAll(false);

			int i = 0; for (auto& pBase : G::Vars)
			{
				if (std::string(pBase->Name()).find("Vars::Hooks::") == std::string::npos)
					continue;

				FToggle(*pBase->As<bool>(), !(i % 2) ? FToggleEnum::Left : FToggleEnum::Right);
				i++;
			}
		} EndSection();
#endif
		break;
	}
	}
}

void CMenu::MenuSearch(std::string sSearch)
{
	using namespace ImGui;

	if (sSearch.empty())
		return;

	static std::vector<BaseVar*> vVars = {};

	static uint32_t uStaticHash = 0;
	if (const uint32_t uCurrHash = FNV1A::Hash32(sSearch.c_str());
		uCurrHash != uStaticHash)
	{
		std::string sSearch2 = sSearch;
		std::transform(sSearch2.begin(), sSearch2.end(), sSearch2.begin(), ::tolower);

		vVars.clear();
		for (auto& pBase : G::Vars)
		{
			if (!Vars::Debug::Options[DEFAULT_BIND] && pBase->m_iFlags & DEBUGVAR)
				continue;

			std::vector<const char*> vSearch = { pBase->Name(), pBase->Section() };
			vSearch.insert(vSearch.end(), pBase->m_vNames.begin(), pBase->m_vNames.end());
			vSearch.insert(vSearch.end(), pBase->m_vValues.begin(), pBase->m_vValues.end());
			for (auto pSearch : vSearch)
			{
				std::string sSearch3 = pSearch;
				if (auto iFind = sSearch3.find("Vars::"); iFind != std::string::npos)
					sSearch3 = sSearch3.replace(iFind, strlen("Vars::"), "");
				if (auto iFind = sSearch3.find("##"); iFind != std::string::npos)
					sSearch3 = sSearch3.replace(iFind, strlen("##"), "");
				std::transform(sSearch3.begin(), sSearch3.end(), sSearch3.begin(), ::tolower);
				if (sSearch3.find(sSearch2) != std::string::npos)
				{
					vVars.push_back(pBase);
					break;
				}
			}
		}

		uStaticHash = uCurrHash;
	}

	if (vVars.empty())
		return;

	uint32_t uLastSection = 0;
	int i = 0; for (auto pBase : vVars)
	{
		int iWidgetEnum = WidgetEnum::Invalid, iTypeEnum = WidgetEnum::Invalid;
		if (auto pVar = pBase->As<bool>())
		{
			iWidgetEnum = pVar->m_iFlags & KEYBIND ? int(WidgetEnum::FKeybind) : int(WidgetEnum::FToggle);
			iTypeEnum = WidgetEnum::FToggle;
		}
		else if (auto pVar = pBase->As<int>())
		{
			if (!pVar->m_vValues.empty()
				|| FNV1A::Hash32(pVar->Name()) == FNV1A::Hash32Const("Vars::ESP::ActiveGroups"))
				iWidgetEnum = iTypeEnum = WidgetEnum::FDropdown;
			else if (pVar->m_sExtra)
				iWidgetEnum = WidgetEnum::FISlider, iTypeEnum = WidgetEnum::FSlider;
			else
				iWidgetEnum = WidgetEnum::FKeybind, iTypeEnum = WidgetEnum::FToggle;
		}
		else if (auto pVar = pBase->As<float>())
			iWidgetEnum = WidgetEnum::FFSlider, iTypeEnum = WidgetEnum::FSlider;
		else if (auto pVar = pBase->As<IntRange_t>())
			iWidgetEnum = WidgetEnum::FIRSlider, iTypeEnum = WidgetEnum::FSlider;
		else if (auto pVar = pBase->As<FloatRange_t>())
			iWidgetEnum = WidgetEnum::FFRSlider, iTypeEnum = WidgetEnum::FSlider;
		else if (auto pVar = pBase->As<std::string>())
			iWidgetEnum = WidgetEnum::FSDropdown, iTypeEnum = WidgetEnum::FDropdown;
		else if (auto pVar = pBase->As<std::vector<std::pair<std::string, Color_t>>>())
			iWidgetEnum = WidgetEnum::FMDropdown, iTypeEnum = WidgetEnum::FDropdown;
		else if (auto pVar = pBase->As<Color_t>())
			iWidgetEnum = WidgetEnum::FColorPicker, iTypeEnum = WidgetEnum::FToggle;
		else if (auto pVar = pBase->As<Gradient_t>())
			iWidgetEnum = WidgetEnum::FGColorPicker, iTypeEnum = WidgetEnum::FToggle;
		else
			continue;

		uint32_t uSection = FNV1A::Hash32(pBase->Section());
		if (uSection != uLastSection)
		{
			if (uLastSection)
				EndSection();
			Section(std::format("{}## {}", pBase->Section(), pBase->Name()).c_str());
			i = 0;
		}
		uLastSection = uSection;

		static int iLastEnum = WidgetEnum::Invalid;
		if (!i || iTypeEnum != iLastEnum)
		{
			if (!i)
			{
				switch (iWidgetEnum)
				{
				case WidgetEnum::FToggle:
				case WidgetEnum::FKeybind:
				case WidgetEnum::FISlider:
				case WidgetEnum::FFSlider:
				case WidgetEnum::FIRSlider:
				case WidgetEnum::FFRSlider:
				case WidgetEnum::FColorPicker:
				case WidgetEnum::FGColorPicker:
					DebugDummy({ 0, H::Draw.Scale(8) });
				}
				i = 2;
			}
			else if (iTypeEnum == WidgetEnum::FToggle && iLastEnum == WidgetEnum::FSlider && (i % 2))
			{
				SetCursorPos({ GetWindowWidth() / 2 + GetStyle().WindowPadding.x / 2, GetRowPos() + H::Draw.Scale(8) });
				i = 0;
			}
			else if (iTypeEnum == WidgetEnum::FSlider && iLastEnum == WidgetEnum::FDropdown && (i % 2) && !pRowSizes->empty())
			{
				auto& tRow = pRowSizes->front();
				tRow.m_vPos.y += H::Draw.Scale(13), tRow.m_vSize.y -= H::Draw.Scale(13);
				SetCursorPos({ GetWindowWidth() / 2 + GetStyle().WindowPadding.x / 2, GetRowPos() });
				i = 0;
			}
			else
				i = 2;
		}
		iLastEnum = iTypeEnum;

		int iOverride = -1;
		switch (iWidgetEnum)
		{
		case WidgetEnum::FToggle:
		{
			auto pVar = pBase->As<bool>();
			if (FToggle(*pVar, !(i % 2) ? FToggleEnum::Left : FToggleEnum::Right, nullptr, iOverride))
			{
				if (FNV1A::Hash32(pVar->Name()) == FNV1A::Hash32Const("Vars::Debug::Options"))
					uStaticHash = 0;
			}
			break;
		}
		case WidgetEnum::FISlider:
		{
			auto pVar = pBase->As<int>();
			const char* sFormat = nullptr;
			switch (FNV1A::Hash32(pVar->Name()))
			{
			case FNV1A::Hash32Const("Vars::Aimbot::Projectile::SplashAirCount"):
				if (!pVar->Map[DEFAULT_BIND])
					sFormat = "random";
			}
			FSlider(*pVar, !(i % 2) ? FSliderEnum::Left : FSliderEnum::Right, sFormat, nullptr, iOverride);
			break;
		}
		case WidgetEnum::FFSlider:
		{
			auto pVar = pBase->As<float>();
			const char* sFormat = nullptr;
			switch (FNV1A::Hash32(pVar->Name()))
			{
			case FNV1A::Hash32Const("Vars::Visuals::Prediction::PlayerDrawDuration"):
			case FNV1A::Hash32Const("Vars::Visuals::Prediction::ProjectileDrawDuration"):
				if (!pVar->Map[DEFAULT_BIND])
					sFormat = "timed";
				break;
			case FNV1A::Hash32Const("Vars::Aimbot::Projectile::SplashRotateX"):
			case FNV1A::Hash32Const("Vars::Aimbot::Projectile::SplashRotateY"):
				if (pVar->Map[DEFAULT_BIND] < 0.f)
					sFormat = "random";
			}
			FSlider(*pVar, !(i % 2) ? FSliderEnum::Left : FSliderEnum::Right, sFormat, nullptr, iOverride);
			break;
		}
		case WidgetEnum::FIRSlider:
		{
			auto pVar = pBase->As<IntRange_t>();
			FSlider(*pVar, !(i % 2) ? FSliderEnum::Left : FSliderEnum::Right, nullptr, nullptr, iOverride);
			break;
		}
		case WidgetEnum::FFRSlider:
		{
			auto pVar = pBase->As<FloatRange_t>();
			FSlider(*pVar, !(i % 2) ? FSliderEnum::Left : FSliderEnum::Right, nullptr, nullptr, iOverride);
			break;
		}
		case WidgetEnum::FDropdown:
		{
			auto pVar = pBase->As<int>();
			FDropdown(*pVar, !(i % 2) ? FDropdownEnum::Left : FDropdownEnum::Right, 0, nullptr, iOverride);
			break;
		}
		case WidgetEnum::FSDropdown:
		{
			auto pVar = pBase->As<std::string>();
			FSDropdown(*pVar, !(i % 2) ? FDropdownEnum::Left : FDropdownEnum::Right, 0, nullptr, iOverride);
			break;
		}
		case WidgetEnum::FMDropdown:
		{
			auto pVar = pBase->As<std::vector<std::pair<std::string, Color_t>>>();
			FMDropdown(*pVar, !(i % 2) ? FDropdownEnum::Left : FDropdownEnum::Right, 0, nullptr, iOverride);
			break;
		}
		case WidgetEnum::FColorPicker:
		{
			auto pVar = pBase->As<Color_t>();
			FColorPicker(*pVar, !(i % 2) ? FColorPickerEnum::Left : FColorPickerEnum::Right, {}, { H::Draw.Scale(12), H::Draw.Scale(12) }, {}, nullptr, iOverride, iOverride);
			break;
		}
		case WidgetEnum::FGColorPicker:
		{
			auto pVar = pBase->As<Gradient_t>();
			FColorPicker(*pVar, true, !(i % 2) ? FColorPickerEnum::Left : FColorPickerEnum::Right, {}, { H::Draw.Scale(12), H::Draw.Scale(12) }, {}, nullptr, iOverride);
			FColorPicker(*pVar, false, !(++i % 2) ? FColorPickerEnum::Left : FColorPickerEnum::Right, {}, { H::Draw.Scale(12), H::Draw.Scale(12) }, {}, nullptr, iOverride);
			break;
		}
		case WidgetEnum::FKeybind:
		{
			const int iSide = !(i % 2) ? FKeybindEnum::Left : FKeybindEnum::Right;
			if (auto pVar = pBase->As<bool>())
			{
				FKeybind(*pVar, iSide);
				break;
			}

			auto pVar = pBase->As<int>();
			std::vector<int> vIgnore = { Vars::Menu::PrimaryKey[DEFAULT_BIND], Vars::Menu::SecondaryKey[DEFAULT_BIND] };
			switch (FNV1A::Hash32(pVar->Name()))
			{
			case FNV1A::Hash32Const("Vars::Menu::PrimaryKey"):
				vIgnore = { Vars::Menu::SecondaryKey[DEFAULT_BIND], VK_LBUTTON, VK_RBUTTON };
				break;
			case FNV1A::Hash32Const("Vars::Menu::SecondaryKey"):
				vIgnore = { Vars::Menu::PrimaryKey[DEFAULT_BIND], VK_LBUTTON, VK_RBUTTON };
			}
			FKeybind(*pVar, iSide, vIgnore);
			break;
		}
		}

		if (iOverride != -2)
			i += i > 1 ? 1 : 2;
	}
	if (uLastSection)
		EndSection();
}
#pragma endregion

#pragma region Draggables
static inline void SquareConstraints(ImGuiSizeCallbackData* data)
{
	data->DesiredSize.x = data->DesiredSize.y = (data->DesiredSize.x + data->DesiredSize.y) / 2;
}

static inline void OptionalConstraints(ImGuiSizeCallbackData* data)
{
	if (U::KeyHandler.Down(VK_SHIFT))
		SquareConstraints(data);
}

struct DragBoxStorage_t
{
	DragBox_t m_tDragBox;
	float m_flScale;
};
static std::unordered_map<uint32_t, DragBoxStorage_t> s_mDragBoxStorage = {};
void CMenu::AddDraggable(const char* sLabel, ConfigVar<DragBox_t>& tVar, bool bShouldDraw, ImVec2 vSize)
{
	using namespace ImGui;

	if (!bShouldDraw)
		return;

	auto tDragBox = FGet(tVar, true);
	auto uHash = FNV1A::Hash32(sLabel);

	bool bContains = s_mDragBoxStorage.contains(uHash);
	auto& tStorage = s_mDragBoxStorage[uHash];

	SetNextWindowSize(vSize, ImGuiCond_Always);
	if (!bContains || tDragBox != tStorage.m_tDragBox || H::Draw.Scale() != tStorage.m_flScale)
		SetNextWindowPos({ float(tDragBox.x - vSize.x / 2), float(tDragBox.y) }, ImGuiCond_Always);

	PushStyleColor(ImGuiCol_WindowBg, {});
	PushStyleColor(ImGuiCol_Border, F::Render.Active.Value);
	PushStyleVar(ImGuiStyleVar_WindowRounding, H::Draw.Scale(3));
	PushStyleVar(ImGuiStyleVar_WindowBorderSize, H::Draw.Scale(1));
	PushStyleVar(ImGuiStyleVar_WindowMinSize, vSize);
	if (Begin(sLabel, nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoSavedSettings))
	{
		ImVec2 vWindowPos = GetWindowPos();

		tDragBox.x = vWindowPos.x + vSize.x / 2, tDragBox.y = vWindowPos.y;
		tStorage = { tDragBox, H::Draw.Scale() };
		FSet(tVar, tDragBox);

		PushFont(F::Render.FontBold);
		ImVec2 vTextSize = FCalcTextSize(sLabel);
		SetCursorPos({ (vSize.x - vTextSize.x) * 0.5f, (vSize.y - vTextSize.y) * 0.5f });
		FText(sLabel);
		PopFont();

		End();
	}
	PopStyleVar(3);
	PopStyleColor(2);
}

struct WindowBoxStorage_t
{
	WindowBox_t m_tWindowBox;
	float m_flScale;
};
static std::unordered_map<uint32_t, WindowBoxStorage_t> s_mWindowBoxStorage = {};
void CMenu::AddResizableDraggable(const char* sLabel, ConfigVar<WindowBox_t>& tVar, bool bShouldDraw, ImGuiSizeCallback fCustomCallback, ImVec2 vMinSize, ImVec2 vMaxSize)
{
	using namespace ImGui;

	if (!bShouldDraw)
		return;

	auto tWindowBox = FGet(tVar, true);
	auto uHash = FNV1A::Hash32(sLabel);

	bool bContains = s_mWindowBoxStorage.contains(uHash);
	auto& tStorage = s_mWindowBoxStorage[uHash];

	SetNextWindowSizeConstraints(vMinSize, vMaxSize, fCustomCallback);
	if (!bContains || tWindowBox != tStorage.m_tWindowBox || H::Draw.Scale() != tStorage.m_flScale)
	{
		SetNextWindowPos({ float(tWindowBox.x - tWindowBox.w / 2), float(tWindowBox.y) }, ImGuiCond_Always);
		SetNextWindowSize({ float(tWindowBox.w), float(tWindowBox.h) }, ImGuiCond_Always);
	}

	PushStyleColor(ImGuiCol_WindowBg, {});
	PushStyleColor(ImGuiCol_Border, F::Render.Active.Value);
	PushStyleVar(ImGuiStyleVar_WindowRounding, H::Draw.Scale(3));
	PushStyleVar(ImGuiStyleVar_WindowBorderSize, H::Draw.Scale(1));
	if (Begin(sLabel, nullptr, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoSavedSettings))
	{
		ImVec2 vWindowPos = GetWindowPos();
		ImVec2 vWinSize = GetWindowSize();

		tWindowBox.w = vWinSize.x, tWindowBox.h = vWinSize.y;
		tWindowBox.x = vWindowPos.x + tWindowBox.w / 2, tWindowBox.y = vWindowPos.y;
		tStorage = { tWindowBox, H::Draw.Scale() };
		FSet(tVar, tWindowBox);

		PushFont(F::Render.FontBold);
		ImVec2 vTextSize = FCalcTextSize(sLabel);
		SetCursorPos({ (vWinSize.x - vTextSize.x) * 0.5f, (vWinSize.y - vTextSize.y) * 0.5f });
		FText(sLabel);
		PopFont();

		End();
	}
	PopStyleVar(2);
	PopStyleColor(2);
}

struct BindInfo_t
{
	const char* sName;
	std::string sType;
	std::string sKey;
	std::string sValue;

	int iBind;
	Bind_t& tBind;
};
 
static std::string BindValue(const Bind_t& tBind)
{
	if (tBind.m_vVars.empty())
		return tBind.m_bActive ? "on" : "off";

	BaseVar* pBase = tBind.m_vVars.front();
	auto fNumber = [](const char* sFormat, auto tValue)
	{
		char sBuffer[64] = {};
		snprintf(sBuffer, sizeof(sBuffer), sFormat, tValue);
		return std::string(sBuffer);
	};

	std::string sValue = tBind.m_bActive ? "on" : "off";  
	if (auto pVar = pBase->As<bool>())
		sValue = pVar->Value ? "on" : "off";
	else if (auto pVar = pBase->As<int>())
	{
		if (!pVar->m_vValues.empty())
		{
			const bool bMulti = pVar->m_iFlags & DROPDOWN_MULTI;
			std::string sEntries;
			int i = 0; for (auto sEntry : pVar->m_vValues)
			{
				if (FNV1A::Hash32(sEntry) == FNV1A::Hash32Const("##Divider"))
					continue;

				if (bMulti ? i < 32 && pVar->Value & (1u << i) : pVar->Value == i)
					sEntries += (sEntries.empty() ? "" : ", ") + ImGui::StripDoubleHash(sEntry);
				i++;
			}
			sValue = sEntries.empty() ? "none" : sEntries;
		}
		else if (pVar->m_sExtra)
			sValue = fNumber(pVar->m_sExtra, pVar->Value);
		else
			sValue = std::to_string(pVar->Value);
	}
	else if (auto pVar = pBase->As<float>())
		sValue = fNumber(pVar->m_sExtra ? pVar->m_sExtra : "%g", pVar->Value);
	else if (auto pVar = pBase->As<IntRange_t>())
		sValue = std::format("{} - {}", pVar->Value.Min, pVar->Value.Max);
	else if (auto pVar = pBase->As<FloatRange_t>())
		sValue = std::format("{:g} - {:g}", pVar->Value.Min, pVar->Value.Max);
	else if (auto pVar = pBase->As<std::string>())
		sValue = pVar->Value;

	sValue = ImGui::TruncateText(sValue, int(H::Draw.Scale(140)));
	if (tBind.m_vVars.size() > 1)
		sValue += std::format(" +{}", tBind.m_vVars.size() - 1);
	return sValue;
}

void CMenu::DrawBinds()
{
	using namespace ImGui;

	if (!F::Binds.m_bDisplay)
		return;

	std::vector<BindInfo_t> vInfo;
	std::function<void(int)> fGetBinds = [&](int iParent)
	{
		for (int iBind = 0; iBind < F::Binds.m_vBinds.size(); iBind++)
		{
			auto& tBind = F::Binds.m_vBinds[iBind];
			if (iParent != tBind.m_iParent || !tBind.m_bEnabled && !m_bIsOpen)
				continue;

			if (tBind.m_iType == BindEnum::Key && !tBind.m_iKey && tBind.m_iInfo != BindEnum::KeyEnum::Always && !m_bIsOpen)
				continue;  

			if (tBind.m_iVisibility == BindVisibilityEnum::Always || tBind.m_iVisibility == BindVisibilityEnum::WhileActive && tBind.m_bActive || m_bIsOpen)
			{
				std::string sType; std::string sInfo;
				switch (tBind.m_iType)
				{
				case BindEnum::Key:
					switch (tBind.m_iInfo)
					{
					case BindEnum::KeyEnum::Hold: { sType = "hold"; break; }
					case BindEnum::KeyEnum::Toggle: { sType = "toggle"; break; }
					case BindEnum::KeyEnum::DoubleClick: { sType = "double"; break; }
					case BindEnum::KeyEnum::Always: { sType = "always"; break; }
					}
					sInfo = tBind.m_iInfo == BindEnum::KeyEnum::Always ? "" : KeybindName(tBind.m_iKey);
					break;
				case BindEnum::Class:
					sType = "class";
					switch (tBind.m_iInfo)
					{
					case BindEnum::ClassEnum::Scout: { sInfo = "scout"; break; }
					case BindEnum::ClassEnum::Soldier: { sInfo = "soldier"; break; }
					case BindEnum::ClassEnum::Pyro: { sInfo = "pyro"; break; }
					case BindEnum::ClassEnum::Demoman: { sInfo = "demoman"; break; }
					case BindEnum::ClassEnum::Heavy: { sInfo = "heavy"; break; }
					case BindEnum::ClassEnum::Engineer: { sInfo = "engineer"; break; }
					case BindEnum::ClassEnum::Medic: { sInfo = "medic"; break; }
					case BindEnum::ClassEnum::Sniper: { sInfo = "sniper"; break; }
					case BindEnum::ClassEnum::Spy: { sInfo = "spy"; break; }
					}
					break;
				case BindEnum::WeaponType:
					sType = "weapon";
					switch (tBind.m_iInfo)
					{
					case BindEnum::WeaponTypeEnum::Hitscan: { sInfo = "hitscan"; break; }
					case BindEnum::WeaponTypeEnum::Projectile: { sInfo = "projectile"; break; }
					case BindEnum::WeaponTypeEnum::Melee: { sInfo = "melee"; break; }
					case BindEnum::WeaponTypeEnum::Throwable: { sInfo = "throwable"; break; }
					}
					break;
				case BindEnum::ItemSlot:
					sType = "slot";
					sInfo = std::format("{}", tBind.m_iInfo + 1);
					break;
				case BindEnum::Misc:
					switch (tBind.m_iInfo)
					{
					case BindEnum::MiscEnum::Spectated:
					case BindEnum::MiscEnum::SpectatedFirst:
					case BindEnum::MiscEnum::SpectatedThird:
						sType = "spectated";
						switch (tBind.m_iInfo)
						{
						case BindEnum::MiscEnum::Spectated: { sInfo = "any"; break; }
						case BindEnum::MiscEnum::SpectatedFirst: { sInfo = "1st"; break; }
						case BindEnum::MiscEnum::SpectatedThird: { sInfo = "3rd"; break; }
						}
						break;
					case BindEnum::MiscEnum::Zoomed:
					case BindEnum::MiscEnum::Aiming:
						sType = "cond";
						switch (tBind.m_iInfo)
						{
						case BindEnum::MiscEnum::Zoomed: { sInfo = "zoomed"; break; }
						case BindEnum::MiscEnum::Aiming: { sInfo = "aiming"; break; }
						}
						break;
					}
					break;
				}
				if (tBind.m_bNot && (tBind.m_iType != BindEnum::Key || tBind.m_iInfo == BindEnum::KeyEnum::Hold))
					sInfo = std::format("not {}", sInfo);

				vInfo.emplace_back(tBind.m_sName.c_str(), sType, sInfo, BindValue(tBind), iBind, tBind);
			}

			if (tBind.m_bActive || m_bIsOpen)
				fGetBinds(iBind);
		}
	};
	fGetBinds(DEFAULT_BIND);
	if (vInfo.empty())
		return;

	static DragBox_t tOld = { -2147483648, -2147483648 };
	DragBox_t tDragBox = m_bIsOpen ? FGet(Vars::Menu::BindsDisplay, true) : Vars::Menu::BindsDisplay.Value;
	if (tDragBox != tOld)
		SetNextWindowPos({ float(tDragBox.x), float(tDragBox.y) }, ImGuiCond_Always);

	float flTypeWidth = 0, flKeyWidth = 0, flNameWidth = 0, flValueWidth = 0;
	PushFont(F::Render.FontSmall);
	for (auto& [sName, sType, sKey, sValue, iBind, tBind] : vInfo)
	{
		flTypeWidth = std::max(flTypeWidth, FCalcTextSize(sType.c_str()).x);
		flKeyWidth = std::max(flKeyWidth, FCalcTextSize(sKey.c_str()).x);
		flNameWidth = std::max(flNameWidth, FCalcTextSize(sName).x);
		flValueWidth = std::max(flValueWidth, FCalcTextSize(sValue.c_str()).x);
	}
	PopFont();
	flTypeWidth += H::Draw.Scale(9), flKeyWidth += H::Draw.Scale(9), flNameWidth += H::Draw.Scale(9), flValueWidth += H::Draw.Scale(9);

	float flWidth = flTypeWidth + flKeyWidth + flNameWidth + flValueWidth + (m_bIsOpen ? H::Draw.Scale(113) : H::Draw.Scale(14));
	float flHeight = H::Draw.Scale(18 * vInfo.size() + (Vars::Menu::BindWindowTitle.Value ? 40 : 12));
	SetNextWindowSize({ flWidth, flHeight }, ImGuiCond_Always);
	PushStyleVar(ImGuiStyleVar_WindowMinSize, { H::Draw.Scale(40), H::Draw.Scale(40) });
	if (Begin("Binds", nullptr, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoSavedSettings))
	{
		ImVec2 vWindowPos = GetWindowPos();

		RenderBackground(F::Render.Background0p5, F::Render.Background2);

		tDragBox.x = vWindowPos.x; tDragBox.y = vWindowPos.y; tOld = tDragBox;
		if (m_bIsOpen)
			FSet(Vars::Menu::BindsDisplay, tDragBox);

		int iListStart = 8;
		if (Vars::Menu::BindWindowTitle.Value)
		{
			PushFont(F::Render.FontLarge);
			SetCursorPos({ H::Draw.Scale(11), H::Draw.Scale(7) });
			FText("Binds");
			PopFont();
			GetWindowDrawList()->AddRectFilled(
				{ vWindowPos.x + H::Draw.Scale(8), vWindowPos.y + H::Draw.Scale(27) },
				{ vWindowPos.x + flWidth - H::Draw.Scale(8), vWindowPos.y + H::Draw.Scale(28) },
				F::Render.Accent);

			iListStart = 34;
		}

		PushFont(F::Render.FontSmall);
		int i = 0; for (auto& [sName, sType, sKey, sValue, iBind, tBind] : vInfo)
		{
			float flPosX = H::Draw.Scale(12);
			const float flPosY = H::Draw.Scale(iListStart + 18 * i);

			if (m_bIsOpen)
				PushTransparent(!F::Binds.WillBeEnabled(iBind), true);

			auto fColumn = [&](const char* sText, const ImVec4& tActive, float flWidth)
			{
				SetCursorPos({ flPosX, flPosY });
				PushStyleColor(ImGuiCol_Text, tBind.m_bActive ? tActive : F::Render.Inactive.Value);
				FText(sText);
				PopStyleColor();
				flPosX += flWidth;
			};
			fColumn(sType.c_str(), F::Render.Accent.Value, flTypeWidth);
			fColumn(sKey.c_str(), F::Render.Active.Value, flKeyWidth);
			fColumn(sName, F::Render.Active.Value, flNameWidth);
			fColumn(sValue.c_str(), F::Render.Accent.Value, flValueWidth);

			if (m_bIsOpen)
			{
				SetCursorPos({ flWidth - H::Draw.Scale(26), H::Draw.Scale(iListStart - 2 + 18 * i) });
				bool bDelete = IconButton(ICON_MD_DELETE, H::Draw.Scale(18));

				SetCursorPos({ flWidth - H::Draw.Scale(51), H::Draw.Scale(iListStart - 2 + 18 * i) });
				bool bNot = IconButton(!tBind.m_bNot ? ICON_MD_CODE : ICON_MD_CODE_OFF, H::Draw.Scale(18));

				PushTransparent(Transparent || tBind.m_iVisibility == BindVisibilityEnum::Hidden, true);
				SetCursorPos({ flWidth - H::Draw.Scale(76), H::Draw.Scale(iListStart - 2 + 18 * i) });
				bool bVisibility = IconButton(tBind.m_iVisibility == BindVisibilityEnum::Always ? ICON_MD_VISIBILITY : ICON_MD_VISIBILITY_OFF, H::Draw.Scale(18));
				PopTransparent(1, 1);

				SetCursorPos({ flWidth - H::Draw.Scale(101), H::Draw.Scale(iListStart - 2 + 18 * i) });
				bool bEnable = IconButton(tBind.m_bEnabled ? ICON_MD_TOGGLE_ON : ICON_MD_TOGGLE_OFF, H::Draw.Scale(18));

				PopTransparent(1, 1);

				PushFont(F::Render.FontRegular);
				PushStyleVar(ImGuiStyleVar_WindowPadding, { H::Draw.Scale(8), H::Draw.Scale(8) });

				if (bEnable)
					tBind.m_bEnabled = !tBind.m_bEnabled;
				else if (bVisibility)
					tBind.m_iVisibility = (tBind.m_iVisibility + 1) % 3;
				else if (bNot)
					tBind.m_bNot = !tBind.m_bNot;
				else if (bDelete)
				{
					if (tBind.m_vVars.size() <= 1 && !F::Binds.HasChildren(iBind) || U::KeyHandler.Down(VK_SHIFT))
						F::Binds.RemoveBind(iBind);
					else
						OpenPopup(std::format("DeleteBind{}", iBind).c_str());
				}

				if (FBeginPopupModal(std::format("DeleteBind{}", iBind).c_str()))
				{
					FText(std::format("Do you really want to delete '{}'{}?", tBind.m_sName, F::Binds.HasChildren(iBind) ? " and all of its children" : "").c_str());

					SetCursorPosY(GetCursorPosY() - 8);
					if (FButton("Yes", FButtonEnum::Left))
					{
						F::Binds.RemoveBind(iBind);
						CloseCurrentPopup();
					}
					if (FButton("No", FButtonEnum::Right | FButtonEnum::SameLine))
						CloseCurrentPopup();

					EndPopup();
				}

				PopStyleVar();
				PopFont();
			}

			i++;
		}
		PopFont();

		End();
	}
	PopStyleVar();
}
#pragma endregion

static inline void ManageVars()
{
	Vars::ESP::ActiveGroups.m_vValues = {};
	for (auto& tGroup : F::Groups.m_vGroups)
		Vars::ESP::ActiveGroups.m_vValues.push_back(tGroup.m_sName.c_str());
}

void CMenu::Render()
{
	using namespace ImGui;

	if (!(GetIO().DisplaySize.x > 160.f && GetIO().DisplaySize.y > 28.f))
		return;

	const bool bWasInKeybind = m_bInKeybind;
	m_bInKeybind = false;
	if (m_bIsOpen)
	{
		for (short iKey = 1; iKey < 255; iKey++)
			U::KeyHandler.StoreKey(iKey);
	}
	else
	{
		U::KeyHandler.StoreKey(Vars::Menu::PrimaryKey.Value);
		U::KeyHandler.StoreKey(Vars::Menu::SecondaryKey.Value);
	}
	if (!bWasInKeybind && (U::KeyHandler.Pressed(Vars::Menu::PrimaryKey.Value) || U::KeyHandler.Pressed(Vars::Menu::SecondaryKey.Value)))
		I::MatSystemSurface->SetCursorAlwaysVisible(m_bIsOpen = !m_bIsOpen);

	PushFont(F::Render.FontRegular);
	if (m_bIsOpen)
	{
		ManageVars();
		DrawMenu();

		AddDraggable("Ticks", Vars::Menu::TicksDisplay, FGet(Vars::Menu::Indicators) & Vars::Menu::IndicatorsEnum::Ticks);
		AddDraggable("Crit hack", Vars::Menu::CritsDisplay, FGet(Vars::Menu::Indicators) & Vars::Menu::IndicatorsEnum::CritHack);
		AddDraggable("Spectators", Vars::Menu::SpectatorsDisplay, FGet(Vars::Menu::Indicators) & Vars::Menu::IndicatorsEnum::Spectators);
		AddDraggable("Ping", Vars::Menu::PingDisplay, FGet(Vars::Menu::Indicators) & Vars::Menu::IndicatorsEnum::Ping);
		AddDraggable("Conditions", Vars::Menu::ConditionsDisplay, FGet(Vars::Menu::Indicators) & Vars::Menu::IndicatorsEnum::Conditions);
		AddDraggable("Seed prediction", Vars::Menu::SeedPredictionDisplay, FGet(Vars::Menu::Indicators) & Vars::Menu::IndicatorsEnum::SeedPrediction);
		AddResizableDraggable("Camera", Vars::Visuals::Simulation::ProjectileWindow, FGet(Vars::Visuals::Simulation::ProjectileCamera), OptionalConstraints);

		F::Render.Cursor = GetMouseCursor();
		m_bWindowHovered = IsWindowHovered(ImGuiHoveredFlags_AnyWindow | ImGuiHoveredFlags_AllowWhenBlockedByPopup | ImGuiHoveredFlags_AllowWhenBlockedByActiveItem);

		if (!DisabledVec.empty())
		{
			IM_ASSERT_USER_ERROR(0, "Calling PopDisabled() too little times: stack overflow.");
			Disabled = false;
			DisabledVec.clear();
		}
		if (!TransparentVec.empty())
		{
			IM_ASSERT_USER_ERROR(0, "Calling PopTransparent() too little times: stack overflow.");
			Transparent = false;
			TransparentVec.clear();
		}
	}
	else
	{
		ActiveMap.clear();
		m_bWindowHovered = false;
	}
	DrawBinds();
	F::Notifications.Draw();
	PopFont();
}

void CMenu::AddOutput(const char* sFunction, const char* sLog, Color_t tColor)
{
	static size_t iID = 0;

	m_vOutput.emplace_back(sFunction, sLog, iID++, tColor);
	while (m_vOutput.size() > m_iMaxOutputSize)
		m_vOutput.pop_front();
}