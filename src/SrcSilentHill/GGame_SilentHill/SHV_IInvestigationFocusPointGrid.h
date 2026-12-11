#ifndef SHV_IINVESTIGATIONFOCUSPOINTGRID_H
#define SHV_IINVESTIGATIONFOCUSPOINTGRID_H

#include "StdDynArray.h"
#include "StdMathVector.h"
#include "StdString.h"

struct TArchive;
struct TIDString;
struct TInstRenderData;
struct TInstRenderDataSphere;
struct TMatrix4;
struct TXMLPropertyFormatter;
struct IInvestigation;
struct IInvestigationFocusPoint;
struct IObject;

enum EFocusPointTypes
{
	TYPE_NONE = -1,
	TYPE_INSPECT,
	TYPE_EXAMINE,
	TYPE_MOVE,
	TYPE_TAKE,
	TYPE_PLACE,
	TYPE_INTERACT,
	TYPE_PUZZLE_KEYPAD,
	TYPE_PUZZLE_LOCK_DIGIT,
	TYPE_PUZZLE_BLOCK_SLIDER,
	TYPE_PUZZLE_WIRE_SWAP,
	TYPE_PUZZLE_BOOK,
	TYPE_MAX
};

struct TXML2DGridLocation : public TVector2Int
{
	void XML_Serialize(TXMLPropertyFormatter& f);
	bool ValidateData(int maxX, int maxY) { return x >= 0 && y >= 0 && x < maxX && y < maxY; }
	bool IsValidLocation() const { return x >= 0 && y >= 0; }
	bool operator==(const TXML2DGridLocation& other) const { return x == other.x && y == other.y; }
	TXML2DGridLocation& operator=(const TXML2DGridLocation& other) { x = other.x; y = other.y; return *this; }
	TXML2DGridLocation() : TVector2Int(-1, -1) {}
	TXML2DGridLocation(const TXML2DGridLocation& other) { x = other.x; y = other.y; }
	TXML2DGridLocation(int sx, int sy) : TVector2Int(sx, sy) {}
	TXML2DGridLocation operator-(const TXML2DGridLocation& arg2);
	TXML2DGridLocation operator+(const TXML2DGridLocation& arg2);
	float GetYLocation() const { return float(y); }
	float GetXLocation() const { return float(x); }
	int GetXCoord() const { return x; }
	int GetYCoord() const { return y; }
	void SetXCoord(int sx) { x = sx; }
	void SetYCoord(int sy) { y = sy; }
	void SetInvalidLocation() { Set(-1, -1); }
	static const TXML2DGridLocation INVALID;
};

TArchive& operator<<(TArchive& archive, TXML2DGridLocation& location);

struct TXMLFocusPointref
{
protected:
	TXML2DGridLocation m_location;
	IInvestigationFocusPoint* m_pFP;
	TString m_name;
	TInstRenderDataSphere* unk10; // PC editor render data

public:
	TXMLFocusPointref(const TString& name = TString("DefaultName"))
		: m_pFP(0), m_name(name), unk10(0) {}
	TXMLFocusPointref(const TXML2DGridLocation& location, const TString& name)
		: m_location(location), m_pFP(0), m_name(name), unk10(0) {}
	TXMLFocusPointref(int x, int y, const TString& name)
		: m_location(x, y), m_pFP(0), m_name(name), unk10(0) {}
	bool ValidateData(int maxX, int maxY);
	bool CheckName(const TXMLFocusPointref& other) const { return m_name != other.m_name; }
	bool CheckLocation(const TXMLFocusPointref& other) const { return !(m_location == other.m_location); }
	bool operator==(const TXMLFocusPointref&) const;
	void XML_Serialize(TXMLPropertyFormatter& f);
	bool CreateFocusPoints(EFocusPointTypes eFocusPointType, IInvestigation* pInvestigationObject, const TMatrix4& worldMat);
	void SetInvitation(TIDString);
	const TXML2DGridLocation& GetLocation() const { return m_location; }
	void SetLocation(const TXML2DGridLocation& location) { m_location = location; }
	void SetLocation(int x, int y) { m_location.Set(x, y); }
	void SlayEdRender(TArray<TInstRenderData*>& renderData, const TMatrix4& worldMat, float scaleX, float scaleY);
	void DebugRender();
	const TString& GetName() { return m_name; }
	IInvestigationFocusPoint* GetFocusPoint() const { return m_pFP; }
};

struct TMXLFocusPointBlock
{
protected:
	TXML2DGridLocation m_upperLeft;
	TXML2DGridLocation m_lowerRight;
	TString m_baseName;
	int m_xStep;
	int m_yStep;
	TArray<TXML2DGridLocation> m_dExcludedLocations;

public:
	TMXLFocusPointBlock() : m_baseName("DefaultName"), m_xStep(1), m_yStep(1) { m_dExcludedLocations.Clear(); }
	void XML_Serialize(TXMLPropertyFormatter& f);
	bool ValidateData(int maxX, int maxY);
	bool CheckName(const TMXLFocusPointBlock&) const;
	bool CheckLocation(const TMXLFocusPointBlock&) const;
	bool operator==(const TMXLFocusPointBlock&) const;
	const TXML2DGridLocation& GetUpperLeft() const { return m_upperLeft; }
	const TXML2DGridLocation& GetLowerRight() const { return m_lowerRight; }
	void CreateFocusPointRefs(TArray<TXMLFocusPointref>& focusPoints);

protected:
	bool IsProtectedLocation(const TXML2DGridLocation& location);
};

struct TXMLFocusPointGrid
{
protected:
	float m_puzzleScaleX;
	float m_puzzleScaleY;
	int m_gridSizeX;
	int m_gridSizeY;
	bool m_bRequiresUniqueFocusPointName;
	TArray<TXMLFocusPointref> m_dFocusPoints;
	TArray<TMXLFocusPointBlock> m_dFocusPointBlocks;
	bool m_bShowArrow;

public:
	TXMLFocusPointGrid()
		: m_puzzleScaleX(1.0f), m_puzzleScaleY(1.0f), m_gridSizeX(-1), m_gridSizeY(-1),
		  m_bRequiresUniqueFocusPointName(false), m_bShowArrow(true)
	{
		m_dFocusPointBlocks.Clear();
		m_dFocusPoints.Clear();
	}
	void XML_Serialize(TXMLPropertyFormatter& f);
	bool ValidateXMLData();
	void PreCacheDataFromXML();
	void CreateXMLAssets();
	bool CreateFocusPoints(EFocusPointTypes eFocusPointType, IInvestigation* pInvestigationObject);
	void SetFocusPointParent(IObject* pParent);
	void Clear();
	int GetGridXSize() { return m_gridSizeX; }
	int GetGridYSize() { return m_gridSizeY; }
	const TArray<TXMLFocusPointref>& GetFocusPointRefs() const { return m_dFocusPoints; }
	TXMLFocusPointref* GetFocusPointRef(const TString& name);
	TXMLFocusPointref* GetFocusPointRef(const TXML2DGridLocation& location);
	TXMLFocusPointref* GetFocusPointRef(IInvestigationFocusPoint* m_pFP);
	void SetRequiresUniqueName(bool bRequiresUniqueName) { m_bRequiresUniqueFocusPointName = bRequiresUniqueName; }
	float GetPuzzleScaleX() { return m_puzzleScaleX; }
	float GetPuzzleScaleY() { return m_puzzleScaleY; }
	void SetShowArrow(bool bShowArrow) { m_bShowArrow = bShowArrow; }
	void SetPuzzleScaleX(float puzzleScaleX) { m_puzzleScaleX = puzzleScaleX; }
	void SetPuzzleScaleY(float puzzleScaleY) { m_puzzleScaleY = puzzleScaleY; }
	const TArray<TMXLFocusPointBlock>& GetFocusPointBlock() { return m_dFocusPointBlocks; }
	void SetInvitation(TIDString);
	void SlayEdRender(TArray<TInstRenderData*>& renderData, const TMatrix4& worldMat);
	void DebugRender();
};

#endif
