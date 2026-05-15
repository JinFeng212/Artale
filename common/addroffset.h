#pragma	once

// MaplestoryM offset values
#define OFFSET_ITEM_PERIOD						0x18	// private Period periodFeature; -> public class Item
#define OFFSET_AUCTION_TAB_RENEWAL				0x54	// public Main.ETab CurrentTab; -> public class Main : AObjectControl
#define OFFSET_AUCTION_CREATE_TIME				0x40	// private DateTime <CreateTime>k__BackingField; -> public class Auction.AuctionItem
#define OFFSET_ITEM_UPGRADE						0xD0	// public Item.BinaryUpgrade Upgrade;
#define OFFSET_ITEM_MASTER_PIECE				0xE8	// public Item.BinaryMasterPiece MasterPiece;
#define OFFSET_ITEM_UPGRADE_LEVEL				0x30	// public Index Index; -> public class Label.Flyweight :
#define OFFSET_EQUIP_JOBSET						0xA8	// public JobSet.Binary JobSet; -> public class Item.BinaryEquip :
#define OFFSET_EQUIP_JOB_INFO					0x18	// public JobSet.EType Type; -> public class JobSet.Binary :
#define OFFSET_ITEM_LEVEL						0x18	// public int Level; -> public class Item.BinaryEquip :
#define OFFSET_EQUP_GRADE						0x30	// public Grade.Flyweight Grade; -> public class Item.BinaryEquip :
#define OFFSET_ITEM_GRADE						0xF8	// public Grade.Flyweight.Type type; -> public class Grade.Flyweight :
#define OFFSET_ITEM_FLYWEIGHT					0x18	// public Item.BinaryFlyweight Flyweight; -> public class Base
#define OFFSET_TRADESELLITEM_LIST				0x70	// public ArrayDictionary<long, Auction.AuctionItem> TradeSellItemTree;
#define OFFSET_CONTENTS_DATA_SELL				0xC0	// public ContentsData.AuctionSellData AuctionSell;
#define OFFSET_INFO_CONTENTS_DATA				0x110	// private ContentsData <ContentsData>k__BackingField;
#define OFFSET_AUCTION_SELL						0xF0	// public Sell Sell; -> public class Main : IControl -> // Namespace: NGameObject.NControl.NAuctionRenewal
#define OFFSET_SELL_SELLLIST					0x68	// public CUIListGrid SellList;
#define OFFSET_AUCTION_ITEMNAME					0x40	// public CUIText ItemName; -> public class SellItem : ListItem
#define OFFSET_AUCTION_WITHDRAW					0x68	// public GameObject ItemWithdraw; -> public class SellItem : ListItem
#define OFFSET_SELECT_NOEXIST_ITEM				0xFC	// public bool SelectNotExistItem;
#define OFFSET_CATEGORY_STRAT_INDEX				0xA8	// public int StartIndex; -> public class Category -> // Namespace: NGameObject.NObject.NField.NControl.NAuctionRenewal.NMain
#define OFFSET_DETAIL_START_IDX					0xB8	// public int StartDetailIndex;
#define OFFSET_GENDER_INFO						0x30	// public Index Index; -> public class Gender.Flyweight : AFlyweight
#define OFFSET_JOB_INDEX_VALUE					0x30	// public Index Index; -> public class Job.Flyweight : AFlyweight
#define OFFSET_PLAYER_LEVEL_1					0x18	// public Level.Flyweight Level; -> public class JobLevel.BinaryFlyweight
#define OFFSET_LEVEL_INFO_OBJECT				0x28	// public Index Index; -> public class Level.Flyweight : AFlyweight
#define OFFSET_DUNGEONPARTY_GROUP				0x10	// private DungeonParty.GroupInfo <Group>k__BackingField; -> public class DungeonParty
#define OFFSET_LREADER_NO						0x28	// public long lLeaderCharNo; -> public class DungeonParty.GroupInfo
#define OFFSET_CHAT_QUICK_CHAT					0x2C8	// public QuickChat QuickChat; -> public class ChnChat : IControl
#define OFFSET_CHAT_DATA						0x30	// public ChatData chatData; -> public class QuickChat : MonoBehaviour
#define OFFSET_PARTY_JOIN_REFUSE				0x98	// public CUIButton BtnRefuse; -> class QuickChat : MonoBehaviour
#define OFFSET_PARTY_JOIN_ACCEPT				0xA0	// public CUIButton BtnAccept; -> class QuickChat : MonoBehaviour


#define OFFSET_AUTO_PLAY_AVAILABLE_1			0x1A5	// public bool UnlimitAutoPlay; -> public class World.BinaryFlyweight -> // Namespace: 
#define OFFSET_CHECK_ICON_OBJ					0x128	// public GameObject CheckIconObject; -> public class RevivePopup : IControl
#define OFFSET_SELECT_AUTO						0xE0	// public SelectAuto SelectAuto; -> public class DirectMovePopup : IControl
#define OFFSET_AUTO_UNFOLDING					0xE0	// public CUIButton BtnUnFolding; -> public class SelectAuto : MonoBehaviour
#define OFFSET_SELECTAUTO_TOGGLE				0x88	// public CUIButton BtnToggle; -> public class SelectAuto : MonoBehaviour
#define OFFSET_CUITEXT_UILABEL					0x50	// public UILabel Label; -> public class CUIText : IComponent
#define OFFSET_WIFIPOPUP_TEXTDISC				0x120	// public CUIText TextDisc; -> public class WifiWarningPopup : IControl
#define OFFSET_SIDEPANEL_KIND                   0x1E8	// private Module_SidePanel.PanelKind crrPanelKind;
#define OFFSET_POPUP_CONFORM					0xF0	// public CUIButton BtnConfirm; -> public class ConfirmPopup : IControl -> // Namespace: NGameObject.NControl.NCommonSimplePopup
#define OFFSET_DISASSEMWARNING_CONFORM			0xF0	// public CUIButton ConfirmButton; -> public class DisassembleWarningPopup : IControl
#define OFFSET_UNSETPOPUP_CONFORM				0xF0	// public CUIButton ConfirmButton; -> public class DisassembleWarningUnsetItemPopup : IControl
#define OFFSET_MULTI_TICKET_AVAILABLE			0x110	// public int AvailableTicketCount; -> public class MultipleUseTicketPopup : IControl
#define OFFSET_MULTI_TICKET_LIMIT				0x114	// public int TicketLimit; -> public class MultipleUseTicketPopup : IControl
#define OFFSET_MULTI_TICKET_COUNT				0x118	// public int MultipleCount; -> public class MultipleUseTicketPopup : IControl
#define OFFSET_DUNGEON_PANEL					0x158	// public DungeonPanel DungeonPanel;
#define OFFSET_DUNGEON_TYPE						0x28	// private DungeonOpenType.DungeonType dungeonType; -> public class DungeonPanel : MonoBehaviour
#define OFFSET_DUTY_FLYWEIGHT					0x48	// public Task.BinaryFlyweight.TPassive Passive;
#define OFFSET_DUTY_FLYWEIGHT_TARGET			0x30	// public int Count; -> public class Task.BinaryFlyweight.TPassive : 
#define OFFSET_DUTY_FLYWEIGHT_TYPE				0x18	// public string Sort; -> public class Task.BinaryFlyweight.TPassive : 
#define OFFSET_TASK_WORLD						0x20	// public string World; -> public class Task.BinaryFlyweight.TPassive :
#define OFFSET_DUTY_PROGRESS					0x20	// private int <PassiveCount>k__BackingField; -> public class Duty.Task
#define OFFSET_DUTY_DAILY_TASK_TREE				0x30	// private Dictionary<int, Duty.Task> dailyTaskTree;
#define OFFSET_DUTY_DAILY_HUNT_TREE				0x130	// private Dictionary<int, Duty.Task> dailyHuntTaskTree;
#define OFFSET_DUTY_BOOST_DUTY_TREE				0x370	// private Dictionary<int, Duty.Task> boostDutyMissionTree;
#define OFFSET_BUTTON_ACTIVE					0x69	// private bool isActive; -> public class CUIButton :

#define OFFSET_BOOST_START_CONFIRM				0x160	// public CUIButton Btn_StartConfirm; -> public class BoostDutyMission : IControl
#define OFFSET_FORGEPOPUP_LEVELUP				0x68	// public LevelUp LevelUp; -> public class ForgePopup : AObjectControl
#define OFFSET_FORGERESULT_POPUP				0x198	// public ResultPopup ResultPopup -> public class LevelUp : IControl -> // Namespace: NGameObject.NControl.NForge
#define OFFSET_FORGEPOPUP_ENCHANT				0x80	// public Enchant Enchant; -> public class ForgePopup : AObjectControl
#define OFFSET_FORGEPOPUP_SCROLL				0x148	// public Scroll Scroll; -> public class ForgePopup : AObjectControl
#define OFFSET_ENCHANT_BUTTON					0xE0	// public CUIButton UpgradeEnableButton; -> public class Enchant : IControl
#define OFFSET_UPGRADE_MINIGAME_POPUP			0x178	// public UpgradeMiniGamePopup UpgradeMiniGamePopup; -> public class Enchant : IControl
#define OFFSET_UPGRADE_RESULT_POPUP				0x170	// public UpgradeResultPopup UpgradeResultPopup; -> public class Enchant : IControl
#define OFFSET_LEVELUP_STATUS					0xF8	// public CUIText LevelStatus; -> public class LevelUp : IControl -> // Namespace: NGameObject.NControl.NForge
#define OFFSET_LEVELUP_MESO						0x268	// public long currentMetho; -> public class LevelUp : IControl -> // Namespace: NGameObject.NControl.NForge
#define OFFSET_ENCHANT_SALE						0x150	// public UpgradeOptionItem Sale; -> public class Enchant : IControl -> // Namespace: NGameObject.NControl.NForge
#define OFFSET_ENCHANT_SALE_DISCOUNT			0x38	// public CUIText Count; -> public class UpgradeOptionItem : MonoBehaviour -> // Namespace: NGameObject.NControl.NForge.NEnchant
#define OFFSET_FORGE_ALCHEMY					0x150	// public Alchemy Alchemy; -> public class ForgePopup : AObjectControl
#define OFFSET_FORGE_COMPOSE					0x78	// public Compose Compose; -> public class ForgePopup : AObjectControl
#define OFFSET_SEL_ITEMLIST						0x60	// public List<Item> SelectItemList;
#define OFFSET_CIUC_CONFIRM						0x100	// public CommonItemUseConfirm Confirm;
#define OFFSET_ITEMUSE_CONFIRMBTN				0x30	// public CUIButton BtnConfirm; -> public class CommonItemUseConfirm :
#define OFFSET_ALCHEMY_EXCEUTE					0x140	// public CUIButton ExecuteButton; -> public class Alchemy : IControl -> // Namespace: NGameObject.NControl.NForge
#define OFFSET_EQUIPLOCK_CONFIRM				0xE0	// public CUIButton ButtonConfirm; -> public class EquipLockSetPopup : IControl
#define OFFSET_STAR_CATCH						0x250	// public CUIButton UseStartCatch; -> public class Enchant : IControl -> // Namespace: NGameObject.NControl.NForge
#define OFFSET_BTN_MESOSALE						0xF0	// private CUIButton button_UseMesoSaleScroll; 
#define OFFSET_DONOT_SHOWAGIAN					0x108	// private CUICheckBox checkBox_DoNotShowAgain;
#define OFFSET_ACTOR_SPEED						0x20	// public int Speed; -> public class Actor.BinaryFlyweight :
#define OFFSET_SERVER_LIST_GROUP				0x130	// public GroupList GroupList; -> public class ServerJoin2 : IControl
#define OFFSET_RECENT_ITEM						0x1A8	// public ChildItem RecentServer; -> public class ServerJoin2 : IControl
#define OFFSET_GAMESERVER_GROUP					0xA0	// private GameServer.Group group; -> public class ChildItem : MonoBehaviour
#define OFFSET_CHARACTER_DATA_START				0x218	// public CharacterSelect.AttachPointItem[] AttachPoint; -> public class CharacterSelect : IControl
#define OFFSET_CHARACTER_REAL_DATA				0x20	// public LobbyUser character -> public class Account.CharacterData
#define OFFSET_CHARACTERDATA_CHARNO				0x10	// public long charNo; -> public class Account.CharacterData
#define OFFSET_JOBSLOTITEM_FLYWEIGHT			0x80	// private Job.Flyweight <JobFlyweight>k__BackingField; -> public class JobSlotItem : UIListItem
#define OFFSET_JOB_SLOTLIST						0x108	// public CUIListNew JobSlotList;
#define OFFSET_UILISTNEW_LIST					0x80	// private List<ListItem> _listItem; -> public class CUIListNew : IComponent
#define OFFSET_CHANNEL_TREE						0x50	// public GameServer.Group Group; -> public class SelectChannel : AObjectControl

#define OFFSET_CHANNEL_INFRA					0x10	// private ushort infraIndex; -> public class GameServer.Channel
#define OFFSET_CHANNEL_CHANNEL					0x12	// private ushort channelIndex; -> public class GameServer.Channel
#define OFFSET_CHANNEL_MAX_CON					0x14	// private int maxConnection; -> public class GameServer.Channel
#define OFFSET_CHANNEL_CONNECTION				0x18	// private int connection; -> public class GameServer.Channel
#define OFFSET_CHANNEL_SHOW_CHANNEL				0x1C	// private bool showChannel; -> public class GameServer.Channel
#define OFFSET_CHANNEL_INSPECT					0x1D	// private bool inspect; -> public class GameServer.Channel
#define OFFSET_CHANNEL_NEWMARK					0x1E	// private bool newMark -> public class GameServer.Channel
#define OFFSET_CHANNEL_ALIVE					0x1F	// private bool alive -> public class GameServer.Channel

#define OFFSET_WORLD_ID_INFO_2					0x1B8	// public World.BinaryFlyweight.TEmigrater Emigrater;
#define OFFSET_WORLD_ID_INFO_3					0x24	// public World.BinaryFlyweight.TEmigrater.EType eType; -> public class World.BinaryFlyweight.TEmigrater :
#define OFFSET_MAP_NAME_TEXT_CONTROL			0xE8	// public CUIText MapName; -> public class Module_StatusContainer : BaseModuleInterface
#define OFFSET_TO_WORLD							0x58	// public World.BinaryFlyweight toWorld; -> public class DirectMovePopup : AObjectControl
#define OFFSET_WARPGATE_NAME					0x50	// public string warpgateName; -> public class WarpgateTrigger : MonoBehaviour
#define OFFSET_GROUPNAME_RENEAL					0x148	// public CUIText WorldGroupName_Renewal;
#define OFFSET_WORLD_MAP_GROUP_SET_LIST			0x158	// public CUIListNew GroupSetList; -> public class Map : IControl
#define OFFSET_WORLD_GROUP_SET_NAME				0x48	// public CUIText TitleBasic; -> public class GroupSetListItem :
#define OFFSET_GROUPSET_BTN						0x40	// public CUIButton Button; -> public class GroupSetListItem : UIListItem
#define OFFSET_GROUPSET_ACTIVE					0x50	// public CUIText TitleActive; -> public class GroupSetListItem : UIListItem
#define OFFSET_CONNECT_WORLD_CODE				0x68	// public CodeRef<World.Flyweight> connectWorldCode; -> public class World.Flyweight.TStarForce : SubFlyweight
#define OFFSET_WORLD_NAME_CODE					0x10	// public string Code; -> public class World.BinaryFlyweight
#define OFFSET_WORLDGROUP_LINKER				0x70	// private List<WorldGroupSet.Flyweight> worldGroupSetLinker;
#define OFFSET_FIELD_MAP						0x108	// public FieldMap FieldMap;
#define OFFSET_FIELDMAP_POINT					0xE0	// public PointContainer PointContainer; -> public class FieldMap : IControl
#define OFFSET_CONTAINER_LIST					0x40	// private List<Point> list; -> public class PointContainer : MonoBehaviour -> // Namespace: NGameObject.NControl.NFieldMap
#define OFFSET_STAR_FORCE						0x1C0	// public World.BinaryFlyweight.TStarForce StarForce; 
#define OFFSET_WORLD_REGIONMAP					0x58	// private readonly List<WorldRegionMapPoint> <PointList>k__BackingField;
#define OFFSET_WORLD_REGION_FLYWEIGHT			0x68	// private WorldRegion.Flyweight <FocusWorldRegion>k__BackingField;
#define OFFSET_NAVI_SELECTITEM					0x48	// public GameObject SelectItem; -> public class NavigationListItem : UIListItem
#define OFFSET_PARTY_REQUEST					0x180	// public CUIButton PartyRequest;
#define OFFSET_EQUIP_PARTS						0x20	// public Parts.Flyweight Parts; -> public class Item.BinaryEquip :
#define OFFSET_PET_BFLYWEIGHT					0x60	// public Pet.BinaryFlyweight Pet; -> public class Dummy.BinaryFlyweight
#define OFFSET_PET_BFLYWEIGHT_FUNCTION			0x60	// public Pet.BinaryFlyweight.BinaryFunction Function;
#define OFFSET_EQUIP_GENDER_INFO				0x98	// public Gender.Flyweight GenderRef; -> public class Item.BinaryEquip :
#define OFFSET_ENCHANT_MAX_LEVEL				0x18	// public int MaxLevel; -> public class Item.BinaryUpgrade :
#define OFFSET_EQUIP_UNIQUE						0x130	// public bool Unique; -> public class Item.BinaryEquip :
#define OFFSET_DISSASEMBLE_SELECTED				0x88	// public List<Item> SelectedItemList; -> public class DisassembleNew : AObjectControl
#define OFFSET_SELECTED_ITEM_LIST				0x68	// public List<SellItemPopup.SelectedItemInfo> SelectedItemList;
#define OFFSET_SELLITEM_STACK_COUNT				0x20	// public int stackCount; -> public class SellItemPopup.SelectedItemInfo
#define OFFSET_CHOICE_POPUP_ITEM_LIST			0xF8	// public CUIListNew ItemList; -> class ItemPopupBoxInfoChoicePopup : IControl
#define OFFSET_CHOICE_POPUP_BTN_USE				0xF0	// public CUIButton BtnUse; -> class ItemPopupBoxInfoChoicePopup : IControl
#define OFFSET_ITEMINFO_CUITEM_SLOT				0x40	// public CUIItemSlot itemIcon; -> public class UnlimitedUpgradeItemList :
#define OFFSET_ITEMSLOT_FLYWEIGHT				0x150	// protected Item.BinaryFlyweight itemFlyweight; -> public class CUIItemSlot : CUITexture
#define OFFSET_ITEMINFO_NAME					0x50	// public CUIText ItemLevel; -> public class ItemSelectListItem : UIListItem
#define OFFSET_ITEMINFO_BTN						0x68	// public CUIButton BtnCheck -> public class ChoiceListItem : UIListItem -> // Namespace: NGameObject.NControl.NItemPopupBoxInfoChoicePopup
#define OFFSET_PACKAGE_CODE						0x28	// public Code Code; -> public class Package.Flyweight : AFlyweight
#define OFFSET_OPTIONONE_CLOSE					0xF0	// public CUIButton CloseButton; -> public class OptionOne : IControl
#define OFFSET_BUTTON_EFFECTS					0x100	// public CUIButton[] BtnEffects; -> public class DamageEffectPopup : IControl
#define OFFSET_PARTY_MEMBER_NAME				0x28	// public string CharName; -> public class Party.Partner
#define OFFSET_PARTY_MEMBER_JOB					0x30	// public int JopIndex; -> public class Party.Partner
#define OFFSET_PARTY_MEMBER_LEVEL				0x34	// public ushort Level; -> public class Party.Partner
#define OFFSET_PARTY_LEADER						0x18	// public Party.Partner Leader; -> public class Party
//////////////////////// public class PartyGroup.GroupData -> Members	////////////////////
#define OFFSET_GROUPDATA_INFRAINDEX				0x10	// public ushort infraIndex; -> public class PartyGroup.GroupData
#define OFFSET_GROUPDATA_CHANNELIDX				0x12	// public ushort channelIndex; -> public class PartyGroup.GroupData
#define OFFSET_GROUPDATA_VERIFY					0x14	// public bool verifty; -> public class PartyGroup.GroupData
#define OFFSET_GROUPDATA_WORLDIDX				0x18	// public ushort worldIndex; -> public class PartyGroup.GroupData
#define OFFSET_GROUPDATA_CHARAC_NO				0x20	// public ulong charNo; -> public class PartyGroup.GroupData
#define OFFSET_GROUPDATA_CHARAC_NAME			0x28	// public string charName; -> public class PartyGroup.GroupData
#define OFFSET_GROUPDATA_LEVEL					0x30	// public int level; -> public class PartyGroup.GroupData
#define OFFSET_GROUPDATA_USER_COUNT				0x34	// public int partyUserCount; -> public class PartyGroup.GroupData
#define OFFSET_GROUPDATA_MAX_COUNT				0x38	// public int partyUserMax; -> public class PartyGroup.GroupData
#define OFFSET_GROUPDATA_STARFORCE_CHECK		0x3C	// public bool StarForceCheck; -> public class PartyGroup.GroupData
#define OFFSET_GROUPDATA_USE_RESTEXP			0x3D	// public bool useRestExp; -> public class PartyGroup.GroupData
#define OFFSET_GROUPDATA_USE_AUTOJOIN			0x3E	// public bool useAutoJoin; -> public class PartyGroup.GroupData
#define OFFSET_GROUPDATA_LIMIT_LEVEL			0x40	// public int limitLevelMin; -> public class PartyGroup.GroupData
#define OFFSET_GROUPDATA_USE_PASSWORD			0x44	// public bool usePassword; -> public class PartyGroup.GroupData
#define OFFSET_GROUPDATA_STARFORCE_MIN			0x48	// public int limitStarForceMin; -> public class PartyGroup.GroupData
#define OFFSET_GROUPDATA_LIMIT_LEVEL_MAX		0x4C	// public int limitLevelMax; -> public class PartyGroup.GroupData
#define OFFSET_GROUPDATA_WORLD_FLYWEIGHT		0x60	// public World.BinaryFlyweight worldFlyweight; -> public class PartyGroup.GroupData
//////////////////////// public class PartyInfo : IHandler -> Members	////////////////////
#define OFFSET_STARPARTY_LEADERNO				0x10		// public ulong PartyLeaderNo; -> public class PartyInfo : IHandler
#define OFFSET_STARPARTY_LEADERNAME				0x18		// public string PartyLeaderName; -> public class PartyInfo : IHandler
#define OFFSET_STARPARTY_INFRA					0x20		// public ushort PartyInfraIndex; -> public class PartyInfo : IHandler
#define OFFSET_STARPARTY_AUTOINVITE				0x22		// public bool isAutoInvite; -> public class PartyInfo : IHandler
#define OFFSET_STARPARTY_USEPWD					0x23		// public bool usePassword; -> public class PartyInfo : IHandler

#define OFFSET_PARTY_TREE						0x40	// public Dictionary<uint, Party.Partner> UserTree;
#define OFFSET_DUNGEONPARTY_USERTREE			0x88	// public Dictionary<long, DungeonParty.GroupInfo.Member> UserTree;
#define OFFSET_DUNGEONPARTY_LEADER				0x28	// public long lLeaderCharNo; -> public class DungeonParty.GroupInfo
#define OFFSET_BTN_PARTYPANEL					0xC0	// public CUIButton Button_PartyPanel;
#define OFFSET_PARTYPANEL_SINGLE				0x48	// public Single Single; -> public class PartyPanel : BaseSidePanel
#define OFFSET_PARTYPANEL_PARTY					0x50	// public Party Party; -> public class PartyPanel : BaseSidePanel
#define OFFSET_SINGEL_CREATEBTN					0x30	// public CUIButton CreateButton; -> public class Single : MonoBehaviour
#define OFFSET_SINGEL_JOINEBTN					0x38	// public CUIButton JoinButton; -> public class Single : MonoBehaviour
#define OFFSET_PARTY_REST						0xF8	// public bool RestCheck; -> public class PartyCreatePopup : IControl
#define OFFSET_PARTYCREATEPOPUP_BTN_LIST		0xE8	// public List<CUIButton> Button_List; -> public class PartyCreatePopup : IControl
#define OFFSET_AUTOMATCH_CANCELBTN				0x38	// public CUIButton AutoMatchCancelButton; -> public class Party : MonoBehaviour
#define OFFSET_ROOT_EXP							0x88	// public GameObject root_EXP; -> public class Party : MonoBehaviour
#define OFFSET_AUTOINVITE_BUTTON				0x228	// public CUIButton AutoInviteButton_InPassword_V2_Normal;
#define OFFSET_INFOBTN_PARTYPOPUP				0x198	// public CUIButton InfoButton_InPasswordSet_V2;
#define OFFSET_PARTYPOPUP_CLOSE					0x298	// public CUIButton CloseButton_password_V2;
#define OFFSET_USERLIST_USERLISTSET				0xE8	// public UserListSet UserListSet; -> public class UserList : IControl
#define OFFSET_USERLISTSET_PARTYSET				0x80	// public PartySet PartySet; -> public class UserListSet : MonoBehaviour
#define OFFSET_USERLISTSET_CLOSE				0xB0	// public CUIButton CloseButton; -> public class UserListSet : MonoBehaviour
#define OFFSET_PARTYSET_KICK					0x30	// public CUIButton BtnKick; -> public class PartySet : MonoBehaviour
#define OFFSET_USERLIST_POPUP					0xC0	// public UserListPopup UserListPopup;
#define OFFSET_PARTY_KICK						0x30	// public PartyKick PartyKick; -> public class UserListPopup : MonoBehaviour
#define OFFSET_PET_HPPOTION						0x120	// public AutoPotionStatus HPPotionStatus; -> public class PetDeckPopup : IControl
#define OFFSET_HPPOTION_LIST					0x48	// public List<AutoPotionStatus.Point> PointList;
#define OFFSET_PET_POTION_RATE					0x2C	// public Integer Rate; -> public class AutoPotion.Flyweight : AFlyweight
#define OFFSET_QUEST_LEVEL						0x60	// public Level.Flyweight RecommendLevel;
#define OFFSET_QUSET_ID							0x20	// public int QuestIndex; -> public class Task.BinaryFlyweight
#define OFFSET_QUSET_ESORT						0x48	// internal Task.ESort sort; -> public class Task.BinaryFlyweight
#define OFFSET_QUEST_NAME						0x18	// public string QuestCode; -> public class Task.BinaryFlyweight
#define OFFSET_QUEST_SUB_INDEX					0x24	// public int SubIndex; -> public class Task.BinaryFlyweight
#define OFFSET_QUEST_CARDLIST					0x98	// public CUIListNew CardList; -> public class QuestPanel : BaseSidePanel
#define OFFSET_QUEST_TASKFLYWEIGHT				0x1F8	// private Task.BinaryFlyweight <Task>k__BackingField; -> public class ListItem : UIListItem
#define OFFSET_QUESTBTN_START					0x70	// public CUIButton Button_Start; -> public class ListItem :

#define OFFSET_QUEST_DLG_LIST					0x108	// public CUIListNew MenuQuestList; -> public class QuestDialog : IControl
#define OFFSET_QUEST_TALK_BTN_NEXT				0x1B8	// public CUIButton TalkNextButton; -> public class QuestDialog : IControl
#define OFFSET_QUEST_TALK_BTN_ACCEPT			0x1C0	// public CUIButton TalkAcceptButton; -> public class QuestDialog : IControl
#define OFFSET_QUEST_TALK_BTN_COMPLETE			0x1C8	// public CUIButton TalkCompleteButton; -> public class QuestDialog : IControl
#define OFFSET_QUEST_TALK_BTN_REFUSE			0x1D0	// public CUIButton TalkRefuseButton; -> public class QuestDialog : IControl
#define OFFSET_QUEST_TALK_BTN_CONFIRM			0x1D8	// public CUIButton TalkConfirmButton; -> public class QuestDialog : IControl
#define OFFSET_QUEST_TALK_BTN_LEFT_REFUSE		0x250	// public CUIButton CommandLeftRefuseButton; -> public class QuestDialog : IControl
#define OFFSET_QUEST_TALK_BTN_LEFT_ACCEPT		0x260	// public CUIButton CommandLeftAcceptButton; -> public class QuestDialog : IControl
#define OFFSET_QUEST_TALK_BTN_SKIP				0x2C8	// public CUIButton SkipButton; -> public class QuestDialog : IControl
#define OFFSET_QUESTAUTO_PLAY					0x388	// public CUIButton QuestAutoPlayButton; -> public class QuestDialog : IControl
#define OFFSET_LISTNEW_CTRL						0x18	// private UIListItem _item; -> public class ListItem -> // Namespace: UIBase.NComponent.NList
#define OFFSET_BTN_CTRL_LISTNEW					0x40	// public CUIButton SelectButton; -> public class QuestDialogItem : UIListItem
#define OFFSET_QRP_CONFIRM_BUTTON               0xC8    // public CUIButton ConfirmButton; -> public class QuestRewardPopup : IControl
#define OFFSET_STORE_FRAME						0xE8	// public Frame Frame; -> public class Store : IControl
#define OFFSET_STORE_FRAME_MAINLIST				0x28	// public UIScrollView MainList; -> public class Frame : MonoBehaviour
#define OFFSET_TRANSFROM_ROOT					0x28	// public Transform contentRoot; -> public class UIScrollView :
#define OFFSET_TEXT_BASIC_NAME					0x48	// public CUIText TextBasicSelectName; -> public class SubTabItem : UIListItem
#define OFFSET_PRODUCT_LISTFY_INDEX				0x28	// public int Index; -> public class ProductList.BinaryFlyweight
#define OFFSET_STOCK_VALUE						0x30	// public int value; -> public class AccountLimiter.Stock
#define OFFSET_SKILL_LANG_FLY					0x2F8	// public Skill.BinaryLanguageFlyweight Language;
#define OFFSET_SKILL_LEVEL						0x24	// public int Level; -> public class Skill.PoolingFlyweight :
#define OFFSET_SKILL_FLYWEIGHT_IDX				0x20	// public int Index; -> public class Skill.PoolingFlyweight :
#define OFFSET_SKILL_TAILFLYWEIGHT				0x90	// public Skill.BinaryFlyweight tailFlyweight;
#define OFFSET_SKILL_BINARY_UPGRADE				0x68	// public Skill.BinaryUpgrade Upgrade; -> public class Skill.PoolingFlyweight :
#define OFFSET_REQUIRED_LEVEL					0x18	// public int RequiredLevel; -> public class Skill.BinaryUpgrade :
#define OFFSET_SKILL_ROOT_FLYWEIGHT				0x30	// public Skill.BinaryFlyweight pLevelRoot; -> public class Skill.BinaryFlyweight
#define OFFSET_SKILLID_PTR						0x28	// public int Index; -> public class Skill.BinaryFlyweight
#define OFFSET_SKILL_SKILLLAYER					0xA8	// public SkillLayer.Flyweight SkillLayer; -> public class Skill.BinaryFlyweight
#define OFFSET_SKILL_FLYWEIGT_IDX				0x30	// public Index Index; -> public class SkillLayer.Flyweight :
#define OFFSET_SKILL_PARENT						0x38	// private Skill.BinaryFlyweight SPParentskill;
#define OFFSET_BUFFUCON_NAME					0x50	// public string Language; -> public class Buff.BinaryFlyweight : BinaryDynamicFlyweight<Buff.Flyweight>
#define OFFSET_SKILLSLOT_BUTTON					0x28	// public CUIButton Button; -> public class SkillSlot : MonoBehaviour -> // Namespace: NGameObject.NControl.NMainInterface
#define OFFSET_FEVER_FLYWEIGHT					0x48	// public Integer MaxPoint; -> public class FeverBuff.Flyweight
#define OFFSET_FEVER_INDEX						0x30	// public Index Index; -> public class FeverBuff.Flyweight :
#define OFFSET_FEVER_MONEY						0x44	// public Integer Money; -> public class FeverBuff.Flyweight :
#define OFFSET_FEVER_CRYSTAL					0x78	// public Integer Crystal; -> public class FeverBuff.Flyweight :
#define OFFSET_FEVER_NEXT_FLYWEIGHT				0xA8	// public FeverBuff.Flyweight nextFlyweight; -> public class FeverBuff.Flyweight :
#define OFFSET_FVERBUFF_CLOSEBTN				0xE0	// public CUIButton BtnClose; -> public class GlobalFeverBuff : IControl
#define OFFSET_SKILLMANAGER_SHOW				0x10	// private int <ShowLayerIndex>k__BackingField; -> public class QuickSkillManager

#define OFFSET_CUR_USE_SKILL					0x70	// private Skill.BinaryFlyweight <Flyweight>k__BackingField; -> public class Skill -> // Namespace: Logic.NFeature.NProperty
#define OFFSET_RECOMSKILL_SET					0x100	// public CUIButton Btn_Set; -> public class RecommendedSkillSettingPopup : IControl
#define OFFSET_RECOM_APPLYPOPUP					0x150	// public RecommendedSkillSettingPopup.ApplyPopup applyPopup;
#define OFFSET_RECOMCONFIRM_BTN					0x20	// public CUIButton Btn_Confirm; -> public class RecommendedSkillSettingPopup.ApplyPopup
#define OFFSET_WORLD_STATIC_BINARYCONTAINER		0x20	// private World.Static.CodeIndexContainer <BinaryContainer>k__BackingField;
#define OFFSET_STARFORCE_LIST					0x30	// public List<int> StarForceList;
#define OFFSET_STARFORCE_WORLDNAME				0x40	// public string WorldName; -> public class World.BinaryFlyweight
#define OFFSET_BINARY_STARFORCE					0x1C0	// public World.BinaryFlyweight.TStarForce StarForce;
#define OFFSET_STARFORCE_COUNT					0x18	// public int Count; -> public class World.BinaryFlyweight.TStarForce :
#define OFFSET_STARFORCE_RECOMMEND_LEVEL		0x24	// public int RecommendationLevel; -> public class World.BinaryFlyweight.TStarForce :
#define OFFSET_STARFORCE_FIELD_LIST				0xF8	// public CUIListNew StarForceFieldList; -> public class StarForceFieldWarpPopup : IControl
#define OFFSET_ONLY_PUBLIC						0x3D8	// public CUIButton BtnOnlyPublicMode; -> public class StarForceFieldWarpPopup : IControl
#define OFFSET_ISSHOWONLY_PUBLIC				0x3F9	// public bool isShowOnlyPublic; -> public class StarForceFieldWarpPopup : IControl
#define OFFSET_NAVIGAION_LIST					0x158	// public CUIListNew NavigationList; -> public class FieldMap : IControl
#define OFFSET_NPC_NAME							0x60	// public CUIText NpcSet_Name; -> public class NavigationListItem : UIListItem
#define OFFSET_AUTOMOVE_BTN						0x128	// public CUIButton AutoMoveButton; -> public class FieldMap : IControl
#define OFFSET_YARD_ENTERBTN					0xF0	// public CUIButton EnterButton; -> public class AdventureYard : IControl
#define OFFSET_COOK_ARROW_UP					0x1B0	// public CUIButton KorJapanGlobalRightArrowBtn; -> public class CookingDungeon : IControl
#define OFFSET_COOK_ARROW_LEFT					0x1B8	// public CUIButton KorJapanGlobalLeftArrowBtn; -> public class CookingDungeon : IControl
#define OFFSET_INTERFACE_CLEAR_POPUP			0x100	// public InterfaceClearPopup ClearPopup;
#define OFFSET_COOKDG_CREATEBTN					0x1C8	// public CUIButton KorJapanGlobalCreateButton;
#define OFFSET_COOKDG_RESELECT					0x1C0	// public CUIButton KorJapanGlobalReSelectButton;
#define OFFSET_COOKDG_CURCOOK_IDX				0x248	// public int currentCookIndex; -> public class CookingDungeon : IControl
#define OFFSET_SELCOOK_POPUP					0xF8	// public InterfaceSelectCooking SelectCookingPopup;
#define OFFSET_SELCOOK_OKBTN					0x20	// public CUIButton OkButton; -> public class InterfaceSelectCooking : MonoBehaviour
#define OFFSET_IGRE_LIST						0x30	// public Ingredients[] Ingredients; -> public class InterfaceSelectCooking : MonoBehaviour
#define OFFSET_DAILY_DUNGEON_MENU_BTN_CONTROL	0x140	// public CUIButton BtnMenu; -> public class Panel : IControl -> // Namespace: NGameObject.NControl.NThemaDungeon.NDailyDungeon
#define OFFSET_DAILY_ENTERBTN					0xF0	// public CUIButton StartButton; -> public class DailyDungeon : IControl
#define OFFSET_DAILY_TICKETCONFIRM				0x368	// public DailyDungeon.EnterConfirmTicketSelect EnterConfirmTicketSelectPopup; -> public class DailyDungeon : IControl
#define OFFSET_DAILY_MAXBTN						0x48	// public CUIButton MaxButton; -> public class DailyDungeon.EnterConfirmTicketSelect
#define OFFSET_DAILY_TICKET_OK					0xB0	// public CUIButton OkButton; -> public class DailyDungeon.EnterConfirmTicketSelect
#define OFFSET_INVADE_RESULT_POPUP				0x150	// public DimensionInvadeResultPopup dimensionInvadeResultPopup;
#define OFFSET_DIMENSION_EXITBTN				0xF0	// public CUIButton exitButton; -> public class DimensionInvadeResultPopup : IControl
#define OFFSET_ELITE_ENTER_CONFIRM_WND			0x1C0	// public WarnningPopup WarnningPopup; -> public class ThemaElite : IControl
#define OFFSET_ELITE_DUNGEON_INFO				0x40	// public CUIButton BtnDungeonInfo; -> public class DungeonInfo : UIListItem -> // Namespace: NGameObject.NControl.NThemaDungeon.NThemaElite
#define OFFSET_EPISODE_CONTINUE					0xE0	// public CUIButton btnContinue; -> public class Control_EpisodeDungeonEpisodeContinue : IControl
#define OFFSET_EPISODE_CLEAR_POPUP				0x1B8	// public EpisodeDungeonClearPopup clearPopup; -> public class Control_EpisodeDungeonInterfaceRenewal : IControl
#define OFFSET_EPISODE_LIST						0x140	// public CUIListNew episodeList; -> public class EpisodeDungeon : IControl
#define OFFSET_EPISODE_LOCK						0x78	// public bool bLock; -> public class EpisodeDungeonEpisodeItem : UIListItem
#define OFFSET_EPISODE_CLEAR					0x70	// public GameObject objClear; -> public class EpisodeDungeonEpisodeItem : UIListItem
#define OFFSET_EPISODE_STORY					0x1A4	// private int selectStory; -> public class EpisodeDungeon : IControl
#define OFFSET_EPISODE_EPISODE					0x1A8	// private int selectEpisode; -> public class EpisodeDungeon : IControl
#define OFFSET_EPISODE_ISPLAYING_ANI			0x150	// private bool isPlayDialogAnimation; -> public class Control_EpisodeDungeonInterfaceRenewal : IControl
#define OFFSET_EPISODE_SKIP						0x130	// public CUIButton btnSkip; -> public class Control_EpisodeDungeonInterfaceRenewal : IControl
#define OFFSET_EPISODE_ANIM_OPENING				0x248	// private Animation curAnimOpening; -> public class Control_EpisodeDungeonInterfaceRenewal : IControl
#define OFFSET_EPISODE_ANIM_START				0x258	// public Animation animStart; -> public class Control_EpisodeDungeonInterfaceRenewal : IControl
#define OFFSET_DRAGDATA_LIST					0x58	// public List<DragControl.DragData> DragDataList;
#define OFFSET_DRAG_COLLIDER					0xF0	// public BoxCollider DragCollider; -> public class DragControl : IControl
#define OFFSET_EVOLVING_INTERFACE_POPUP			0xE0	// public InterfacePopup AllClearPopup; -> public class EvolvingSystemInterface : IControl
#define OFFSET_EVOLVING_FINAL_POPUP				0xE8	// public InterfacePopup FinalPopup; -> public class EvolvingSystemInterface : IControl
#define OFFSET_EVOLVING_GLOBALFINAL_POPUP		0xF0	// public InterfacePopup GlobalFinalPopup;
#define OFFSET_EXPEDITION_BOSS_LIST				0x120	// public CUIListNew BossList; -> public class ThemaExpeditionInfoPopup : IControl
#define OFFSET_EXPDG_ENTERBTN					0xF0	// public CUIButton btnStart; -> public class Control_ExpTimeDungeon : IControl
#define OFFSET_EXPDG_BACK						0xE0	// public GameObject objResultPopup; -> public class Control_ExpTimeDungeonInterface : IControl
#define OFFSET_MAIN_LADDERINFO					0xE8	// public Main.LadderInfo Ladder; -> public class Main : IControl -> // Namespace: NGameObject.NControl.NGuildLadderPopup
#define OFFSET_MINI_NEW_INFO_POPUP				0xE0	// public NewInfoPopup InfoPopup; -> public class NewMiniDungeonPopup : IControl
#define OFFSET_MINI_PLAYTIME					0x20	// public NewPlayTime PlayTime; -> public class NewInfoPopup : MonoBehaviour
#define OFFSET_MINIDUNGEON_INFO_POPUOP			0xE0	// public MiniDungeonInfoPopup InfoPopup; -> public class MiniDungeon2Popup : IControl
#define OFFSET_MINI_MONSTER_LIST				0x38	// public CUIListNew MonsterList; -> public class MiniDungeonInfoPopup : MonoBehaviour
#define OFFSET_MINI_BOOSTER						0x28	// public NewBuffBooster BuffBooster; -> public class NewInfoPopup : MonoBehaviour
#define OFFSET_MINI_BOOSTER_UI_LIST				0x20	// public List<NewBuffBoosterItem> BuffList; -> public class NewBuffBooster : MonoBehaviour
#define OFFSET_MIN_ENTER_BTN					0x50	// public CUIButton EnterButton; -> public class MiniDungeonInfoPopup : MonoBehaviour
#define OFFSET_MINI_RESULT_DIALOG				0xF0	// public MiniDungeonResultPopup MiniDungeonResultPopup; -> public class NewMiniDungeon : IControl
#define OFFSET_MINI_CONTINUE_DIALOG_CONTROL		0xE8	// public NewContinuePopup ContinuePopup; -> public class NewMiniDungeonPopup : IControl
#define OFFSET_BATTLER_REPORT					0x108	// public InterfaceBattleReport BattleReport; -> public class MonHuntInterface : IControl
#define OFFSET_MPARK_ENTERBTN					0x100	// public CUIButton EnterButton; -> public class MonsterParkDungeon : IControl
#define OFFSET_MAJORTAB_BTN						0x50	// public CUIButton Button; -> public class CombinedDutyMajorTabListItem : UIListItem

#define OFFSET_MTOWER_ENTER_BTN					0xF8	// public CUIButton btnEnter; -> public class MTower : IControl
#define OFFSET_MTOWER_RESULTPOPUP				0x110	// public MTowerResultPopup ResultPopup; -> public class MTowerInterface : IControl
#define OFFSET_PYRAMID_DIFFICULTY				0x60	// private int <ModeIndex>k__BackingField; -> public class NetPyramid : AObjectControl
#define OFFSET_WALKER_ABSOLUTE					0x4C	// private Coordinate.Absolute absolute;
#define OFFSET_DISASSEM_AUTOSETTING				0xF8	// public CUIButton IncludeMyRaceButton; -> public class DisassembleAutoSettingPopup : IControl
#define OFFSET_SELL_AUTOSETTING					0x138	// public CUIButton IncludeMyRaceButton; -> public class SellItemAutoSettingPopup : IControl
#define OFFSET_POTIONSETP_LIST					0x2B8	// public List<CUIButton> PotionStepButtonList;
#define OFFSET_MINIGAME_POOL					0x180	// public DragControl.MiniGameObjectPool minigameObjectPool;
#define OFFSET_FISHMOVE_INDEX					0x90	// public int currentIndex; -> public class FishMove : MonoBehaviour -> // Namespace: NGameObject.NControl.NThemaDungeon.NEpisodeDungeon.NEpisodeDungeonMiniGame
#define OFFSET_CONFIG_DEVICE					0x18	// private Device device; -> internal class Static
#define OFFSET_FREEPASS_BTN						0xE0	// public CUIButton FreePassButton; -> public class EventMultiDayAttendPopup : IControl
#define OFFSET_EXIST_NICK_POPUP					0x1D8	// public GameObject ExistNickPopup; -> public class LobbyPopup : IControl
#define OFFSET_BURNING_EVENT_INDEX				0x30	// public Index Index; -> public class BurningCharacter.Flyweight :
#define OFFSET_CREATECHARACTER_BTN				0xE8	// public CUIButton CreateCharacterButton; -> public class CharacterSelect : IControl
#define OFFSET_RACE_LIST						0x108	// public CUIListNew RaceList; -> public class RaceSelect : IControl
#define OFFSET_RACESELECT_RETURN				0x100	// public CUIButton ReturnButton; -> public class RaceSelect : IControl
#define OFFSET_RACE_FLYWEIGHT					0x90	// private Race.Flyweight <Flyweight>k__BackingField; -> public class ListItem : UIListItem
#define OFFSET_RACE_INDEX						0x28	// public Index Index; -> public class Race.Flyweight : AFlyweight
#define OFFSET_USERLIST_GROUP					0x40	// public CUIListNew UserListGroup; -> public class UserListSet : MonoBehaviour
#define OFFSET_USERLISTITEMSET_NAME				0x60	// public CUIText TextName; -> public class UserListItemSet : UIListItem
#define OFFSET_USERLISTITEMSET_CHECKBTN			0xF8	// public CUIButton BtnCheckBox; -> public class UserListItemSet : UIListItem
#define OFFSET_PARTYSET_NAME					0x80	// public CUIText PartySet_PartyName;
#define OFFSET_JEWEL_RENEWAL					0x50	// public JewelCombineRenewal CombinePage;
#define OFFSET_JEWEL_TAB						0x30	// public CUITab Tab; -> public class JewelRenewal : MonoBehaviour
#define OFFSET_JEWEL_SLOTITEM					0xE0	// public Item BaseSlotItem; -> public class JewelCombineRenewal : IControl
#define OFFSET_JEWELCOMBINE_METHO				0x2D8	// public CUIText Metho; -> public class JewelCombineRenewal : IControl
#define OFFSET_BAG_ITEMLIST						0x168	// public CUIListGrid ItemList; -> public class BagRenewal : IControl
#define OFFSET_BAG_RENEWAL_SLOT					0x38	// public CUIItemSlot ItemSlot; -> public class BagSlotRenewal : MonoBehaviour
#define OFFSET_VIOETTA_ANSWER_STATE				0x88	// public TweenScale DescAnim; -> public class MainPopup : MonoBehaviour
#define OFFSET_SELECT_BUTTONS					0x70	// public List<CUIButton> SelectButtons; -> public class MainPopup : MonoBehaviour
#define OFFSET_VIOLETTA_MAIN_POPUP				0xE0	// public MainPopup MainPopup; -> public class ViolettaPopup : IControl
#define OFFSET_VIOLETTA_NOTIFY_POPUP			0xE8	// public NotifyPopup NotifyPopup; -> public class ViolettaPopup : IControl
#define OFFSET_VIOLETTA_SUCCESS_POPUP			0xF0	// public SuccessPopup SuccessPopup; -> public class ViolettaPopup : IControl
#define OFFSET_VIOLETTA_FAIL_POPUP				0xF8	// public FailPopup FailPopup; -> public class ViolettaPopup : IControl
#define OFFSET_MENU_NEWMARK						0x40	// public GameObject NewMark; -> public class BaseSlot : MonoBehaviour -> // Namespace: NGameObject.NControl.NMenu
#define OFFSET_ABASIVE_COUNT_POPUP				0x1C0	// public AbrasiveCountPopup AbrasiveCountPopup; -> public class LevelUp : IControl
#define OFFSET_QUICKCON_CLOSE					0xE8	// public CUIButton BtnClose; -> public class QuickContentsPopup : IControl
#define OFFSET_BOOST_SELCONFORM					0x108	// public CUIButton Btn_StartConfirm; -> public class BoostDutyMissionSelectPopup : IControl
#define OFFSET_TEXT_MINIDUMMY					0x60	// public CUIText TextLevelDummyA; -> public class MiniDungeonMonsterSetItem : UIListItem

#define OFFSET_PARTS_CODE						0x30	// public Code Code; -> public class Parts.Flyweight : AFlyweight
#define OFFSET_ITEMPOPUP_POPUP					0xE0	// public Popup Popup_Base; -> public class ItemPopup : IControl
#define OFFSET_POPUP_BUTTONSET					0x30	// public ButtonSet ButtonSet; -> public class Popup : MonoBehaviour
#define OFFSET_BTNSET_BTNUSE					0xB8	// public CUIButton BtnUse; -> public class ButtonSet : MonoBehaviour

// 
#define OFFSET_STARPARTY_SLOTBTN				0x80	// public CUIButton SlotButton; -> public class StarForceFieldWarpPopupItem : UIListItem
#define OFFSET_PARTY_PARTYCNT					0xB0	// public CUIText PartyCount; -> public class StarForceFieldWarpPopupItem : UIListItem
#define OFFSET_STAR_PARTYLEADER					0xB8	// public CUIText PartyLeader; -> public class StarForceFieldWarpPopupItem : UIListItem
#define OFFSET_PARTY_LEADERNO					0xC0	// public ulong PartyLeaderNo; -> public class StarForceFieldWarpPopupItem : UIListItem
#define OFFSET_PARTY_LIMIT_LEVEL				0xF0	// public int PartyLimitLevel; -> public class StarForceFieldWarpPopupItem : UIListItem
#define OFFSET_PARTY_USEPWD						0x100	// public bool UsePassword; -> public class StarForceFieldWarpPopupItem : UIListItem
#define OFFSET_PARTY_CHANNELIDX					0x130	// public int PartyChannelIndex; -> public class StarForceFieldWarpPopupItem : UIListItem
#define OFFSET_PARTY_WORLDFLY					0x170	// private World.BinaryFlyweight clientFlyweight; -> public class StarForceFieldWarpPopupItem : UIListItem

#define OFFSET_MINI_MONSTER_IS_OBJECT1			0x70	// public GameObject SelectBG; -> public class MiniDungeonMonsterSetItem : UIListItem
#define OFFSET_CHARACTER_INFOVIEW				0x150	// private List<CharacterInfoView> views; -> public class CharacterChangePopup : IControl
#define OFFSET_CHANGEPOPUP_BUTTON				0x30	// public CUIButton selectButton; -> public class CharacterInfoView : -> // Namespace: NGameObject.NControl.NCharacterChange
#define OFFSET_CHANGEPOPUP_NAME					0x48	// public CUIText NameText; -> public class CharacterInfoView : -> // Namespace: NGameObject.NControl.NCharacterChange
#define OFFSET_CANJION_PARTY					0x3FB	// public bool isGetCanJoinParty; -> public class StarForceFieldWarpPopup : IControl
#define OFFSET_BTN_CANJION						0x3E8	// public CUIButton BtnCanJoinPartyMode; -> public class StarForceFieldWarpPopup : IControl
#define OFFSET_BURNING_LIST						0xF0	// public List<CUIButton> CheckButtonList;
#define OFFSET_EVENT_DUTY						0x60	// private Dictionary<int, EventDuty.Task> eventDutyTree; -> public class MainInterface :
#define OFFSET_JEWEL_COLER						0x34	// public JewelColor.Flyweight.EJewelColor eJewelColor; -> public class JewelColor.Flyweight :
#define OFFSET_JEWEL_GRADE						0x34	// public JewelGrade.Flyweight.EJewelGrade eJewelGrade; -> public class JewelGrade.Flyweight :
#define OFFSET_TMEMA_QUESTDLG					0x118	// public ThemaDungeonQuestDialog questDialog;
#define OFFSE_THEMA_NEXTBTN						0x60	// public CUIButton NextButton; -> public class ThemaDungeonQuestDialog : MonoBehaviour
#define OFFSET_EPISODE_SPLETTER					0x1B0	// public EpisodeDungeonSpecialLetter letter; -> public class Control_EpisodeDungeonInterfaceRenewal : IControl
#define OFFSET_LETTER_CLOSE						0x88	// public CUIButton btnPopupClose; -> public class EpisodeDungeonSpecialLetter : MonoBehaviour
#define OFFSET_CHILDITEM_TEXT					0x40	// public CUIText Name; -> public class ChildItem : MonoBehaviour
#define OFFSET_MAILBOX_BTNS						0xE8	// public CUIButton[] BtnTabs; -> public class MailBox : IControl
#define OFFSET_GUIDE_NEXT						0x100	// public CUIButton Btn_Next; -> public class Control_PCGuidePopup : IControl
#define OFFSET_GUIDE_CONFIRM					0x118	// public CUIButton Btn_Confirm; -> public class Control_PCGuidePopup : IControl
#define OFFSET_GUIDE_CLOSE						0x120	// public CUIButton Btn_Close; -> public class Control_PCGuidePopup : IControl
#define OFFSET_FROM_PLACE						0x28	// private Place.BinaryFlyweight _fromPlace;
#define OFFSET_LEVELUP_EXECUTE					0x158	// public CUIButton ExecuteButton; -> public class LevelUp : IControl
#define OFFSET_ACCOUNT_SELECTDATA				0x158	// private Account.CharacterData selectedData;
#define OFFSET_CHANGEPOPUP_CHANGE				0xF0	// public CUIButton ChangeButton; -> public class CharacterChangePopup : IControl
#define OFFSET_CHANGEPOPUP_MOVE					0xF8	// public CUIButton MoveSelectButton; -> public class CharacterChangePopup : IControl
#define OFFSET_CHANGEPOPUP_CANCEL				0xE0	// public CUIButton CancelButton; -> public class CharacterChangePopup : IControl
#define OFFSET_CHANGEPOPUP_LIST					0x150	// private List<CharacterInfoView> views;
#define OFFSET_INITIAL_POPUP					0x70	// private InitialPopup <InitialPopup>k__BackingField;
#define OFFSET_VERSION_FAILBTN					0xE0	// public CUIButton VersionFailExitButton;
#define OFFSET_EPISODE_LETTER					0x1C8	// public EpisodeDungeonSpecialLetter letter; -> public class EpisodeDungeonInterface : IControl
#define OFFSET_EPISODE_CLOSE					0x88	// public CUIButton btnPopupClose; -> public class EpisodeDungeonSpecialLetter : MonoBehaviour
#define OFFSET_SELECT_BOSS						0x40	// public CUIButton BtnSelect; -> public class ThemaExpeditionInfoBossItem : UIListItem
#define OFFSET_MODEBTN_LIST						0x140	// public List<ThemaExpeditionInfoPopup.ModeButton> ModeButtonList;
#define OFFSET_EXPMODE_BTN						0x18	// public CUIButton BtnMode; -> public class ThemaExpeditionInfoPopup.ModeButton
#define OFFSET_THEMAEXP_QUICKENTER				0x178	// public CUIButton BtnQuickEnter; -> public class ThemaExpeditionInfoPopup : IControl
#define OFFSET_FORGEITEM_SLOT					0x38	// public CUIItemSlot Slot; -> public class ForgeItemSlot : ListItem
#define OFFSET_UIITEMSLOT_FEATURE				0x168	// protected Item itemFeature; -> public class CUIItemSlot : CUITexture
#define OFFSET_SKILLLIST_FLEX					0x110	// public CUIListFlex SkillListFlex; -> public class HyperStat : IControl
#define OFFSET_HYPERSKILL_NAME					0x58	// public CUIText Name; -> public class HyperStatSkillListItem : UIListItem
#define OFFSET_LVUPCURRENT_MESO					0x1C8	// public long CurrentMetho; -> public class HyperStatLvUpPopup : IControl
#define OFFSET_LVUP_CONFIRM						0xF0	// public CUIButton BtnConfirm; -> public class HyperStatLvUpPopup : IControl
#define OFFSET_NPC_BYNARFLY						0x58	// public NPC.BinaryFlyweight Npc;
#define OFFSET_GATE_ELEMENT						0x40	// public Elements<WorldGroup.WorldElement> GateElements;
#define OFFSET_AGIT_CONTENT						0x380	// public GuildInformationPopup_V2.RenewalAgit AgitContentInfo;
#define OFFSET_CAMPFIRE_BTN						0xE8	// public CUIButton CampfireButton; -> public class GuildCampFirePopup : IControl
#define OFFSET_CAMPFIRE_START					0x130	// public CUIButton CampfireStartButton; -> public class GuildCampFirePopup : IControl
#define OFFSET_MAPLETREE_POPUP					0x130	// public MapleTreeBuffPopup MapleTreeBuffPopup_V2;
#define OFFSET_SALARY_POPUP						0x138	// public SalaryPopup SalaryPopup_V3;
#define OFFSET_RABDOMBOX_CONFIRM				0xF0	// public CUIButton ConfirmButton; -> public class RandomBoxResultPopup : IControl
#define OFFSET_STORAGE_INDEX					0x28	// public Index Index; -> public class Storage.Flyweight : AFlyweight
#define OFFSET_DUTYSKIP_BTN						0x170	// public CUIButton DutySkipBtn; -> public class MiniDungeon2EnterPopup : IControl
#define OFFSET_MINIRESULT_OPEN					0xF8	// public bool InGameOpen; -> public class MiniDungeonResultPopup : IControl
#define OFFSET_MONSTERPARK_LIST					0x118	// public CUIListNew DungeonList; -> public class MonsterParkDungeon : IControl
#define OFFSET_MONSTERDG_SELECT					0x68	// public CUIButton button; -> public class MonsterParkDungeonListItem : UIListItem
#define OFFSET_MULUNGDG_EXITBTN					0xE0	// public CUIButton ExitButton; -> public class MulungDojoResultPopup : IControl
#define OFFSET_PARTYMEMBER_SLOT					0x30	// private List<PartyMemberSlot> partyMemberList;
#define OFFSET_PARTYSLOT_NAME					0x40	// public CUIText Name; -> public class PartyMemberSlot : MonoBehaviour
#define OFFSET_SLOT_LEAVEBTN					0x50	// public CUIButton PartyLeaveButton; -> public class PartyMemberSlot : MonoBehaviour
#define OFFSET_SLOT_SHOWINFO					0x58	// public CUIButton ShowInfoPopup; -> public class PartyMemberSlot : MonoBehaviour
#define OFFSET_KICK_CONFIRM						0x28	// public CUIButton BtnConfirm; -> public class PartyKick : MonoBehaviour
#define OFFSET_CATALOG_FLYWEIGHT				0x70	// private Catalog.Flyweight catalogFlyweight; -> public class Store : AObjectControl
#define OFFSET_PRODUCT_PRICE					0x50	// public int Price; -> public class ProductList.BinaryFlyweight
#define OFFSET_NAVIGATE_SELECT					0x40	// public CUIButton SelectButton; -> public class NavigationListItem : UIListItem
#define OFFSET_AUTOMOVE_SET						0xE0	// public MapSetPopup.PossibleSet AutoMoveSet;
#define OFFSET_MOVESET_BTB						0x28	// public CUIButton MoveButton; -> public class MapSetPopup.PossibleSet
#define OFFSET_MONEY_TRANSACTION				0xE8	// public MoneyTransaction MoneyTransaction;
#define OFFSET_MONEY_NUMBTN						0x58	// public CUIButton Number1Button; -> public class MoneyTransaction : MonoBehaviour
#define OFFSET_TRAN_MONEY_VALUE					0x38	// public CUIText MoneyValue; -> public class MoneyTransaction : MonoBehaviour
#define OFFSET_MONEY_MAXBTN						0xB8	// public CUIButton MaxButton; -> public class MoneyTransaction : MonoBehaviour
#define OFFSET_GET_ATTENDANCEBTN				0xE8	// public CUIButton GetAttendanceButtno; -> public class GuildInformationPopup_V2 : IControl
#define OFFSET_CAMPFIRE_POPUP					0x128	// public CampfireBuffPopup CampfireBuffPopup; -> public class GuildSubPopup : IControl
#define OFFSET_CAMPFIRE_CONFIRM					0x28	// public CUIButton ConfirmButton; -> public class CampfireBuffPopup : MonoBehaviour
#define OFFSET_SCROLL_EXECUTEBTN				0xF0	// public CUIButton ExecuteButton; -> public class Scroll : IControl
#define OFFSET_SCROLL_LIST						0x108	// public CUIListNew list_SelectItems; -> public class ItemSelectPopupForScroll : IControl
#define OFFSET_SCROLLPOPUP_CONFIRM				0x48	// public CUIButton Select; -> public class ItemSelectPopupForScroll_ListItem : UIListItem
#define OFFSET_VISIBLE_SKIP_BTN					0x60	// public bool VisibleSkipButton; -> public class ActionCommandSkipInterfaceObject :
#define OFFSET_SKIPINTER_SKIP					0xE0	// public CUIButton SkipButton; -> public class ActionCommandSkipInterface : IControl
#define OFFSET_CUITAB_BTNLIST					0x38	// public GameObject[] arrObj; -> public class CUIGroup : IComponent
#define OFFSET_FISHDATA_LIST					0x50	// public List<DragControl.FishData> FishDataList; -> public class DragControl : AObjectControl
#define OFFSET_EQUIP_LEVEL_VALUE				0x10	// public int Level; -> class Level.BinaryFlyweight
#define OFFSET_EQUIP_IS_MAXLEVEL				0x28	// public bool MaxLevel; -> class Level.BinaryFlyweight
#define OFFSET_COMPOSE_EXECUTEBTN				0x110	// public CUIButton ExecuteButton; -> public class Compose : IControl
#define OFFSET_RESULTPOPUP_COMPOSE				0x160	// public ResultPopup ResultPopup; -> public class Compose : IControl
#define OFFSET_COMPOSE_RES_CONFIRM				0x38	// public CUIButton ConfirmButton; -> public class ResultPopup : MonoBehaviour
#define OFFSET_BONUS_REWARDLIST					0x178	// public CUIListNew BonusRewardList;
#define OFFSET_BONUS_REWARDBTN					0x78	// public CUIButton RewardBtn; -> public class BonusRewardListItem : UIListItem





#define OFFSET_DICTIONARY_COUNT					0x20	//
#define OFFSET_DICTIONARY_LIST					0x18	//
#define OFFSET_MENU_MAPLEADVENTURE				43		// public const Menu.EType MapleAdventure = 
#define OFFSET_MENU_GUILD						12		// public const Menu.EType Guild =
#define OFFSET_MENUTYPE_TOPMAIL					1004	// public const Menu.EType Top_Mail = 
#define ENUM_VALUE_MTOWER_CONTENTTYPE			14		// public const QuickContents.Flyweight.EContent MTower =
#define ENUM_VALUE_COOKING_CONTENTTYPE			10		// public const QuickContents.Flyweight.EContent CookingDungeon =
#define ENUM_VALUE_MONSTERPARK_CONTENTTYPE		31		// public const QuickContents.Flyweight.EContent MonsterParkDungeon =
#define ENUM_VALUE_ELITEDUNGEON_CONTENTTYPE		32		// public const QuickContents.Flyweight.EContent ThemaElite =
#define ENUM_VALUE_EXPTIMEDG_CONTENTTYPE		25		// public const QuickContents.Flyweight.EContent ExpTimeDungeon = 

#define OFFSET_CHARACTER_DATA_OFFSET			0x20	// private static void ClearCharacterSlot(int slotOffset);
#define OFFSET_BUFF_BINARYFLYWEIGHT				0x20	// private Buff.BinaryFlyweight <Flyweight>k__BackingField; -> public class BuffManager.Buff
