[BaseContainerProps()]
class REDEN_VariantEntry
{
	[Attribute("", UIWidgets.ResourcePickerThumbnail, desc: "Vehicle Prefab", params: "et")]
	ResourceName m_sResourceName;

	[Attribute("", desc: "Display Name")]
	string m_sDisplayName;

	[Attribute(params: "edds imageset", uiwidget: UIWidgets.ResourcePickerThumbnail)]
	ResourceName m_Image;
}
