/*
This file belongs to FrameGraph.
See LICENSE file in root folder.
*/
#pragma once

#include "RenderGraph/FrameGraphPrerequisites.hpp"

namespace crg
{
	/**
	*\brief
	*	Wrapper around VkWriteDescriptorSet, owning the descriptor infos it points to.
	*\remarks
	*	When built from the owning constructors, the destination set and the infos pointers are filled by update().
	*/
	struct WriteDescriptorSet
	{
		/**
		*\brief
		*	Creates a write, with empty infos, to be filled afterwards.
		*\param[in] dstBinding
		*	The destination binding index.
		*\param[in] dstArrayElement
		*	The first array element to update.
		*\param[in] descriptorCount
		*	The number of descriptors to update.
		*\param[in] descriptorType
		*	The descriptors type.
		*/
		WriteDescriptorSet( uint32_t dstBinding
			, uint32_t dstArrayElement
			, uint32_t descriptorCount
			, VkDescriptorType descriptorType )
			: vk{ VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, nullptr, VkDescriptorSet{}, dstBinding, dstArrayElement, descriptorCount, descriptorType, nullptr, nullptr, nullptr }
			, needsUpdate{ true }
		{
		}
		/**
		*\brief
		*	Creates a write for a single image descriptor.
		*\param[in] dstBinding
		*	The destination binding index.
		*\param[in] dstArrayElement
		*	The first array element to update.
		*\param[in] descriptorType
		*	The descriptors type.
		*\param[in] imageInfos
		*	The image descriptor info.
		*/
		WriteDescriptorSet( uint32_t dstBinding
			, uint32_t dstArrayElement
			, VkDescriptorType descriptorType
			, VkDescriptorImageInfo imageInfos )
			: imageInfo{ 1u, imageInfos }
			, vk{ VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, nullptr, VkDescriptorSet{}, dstBinding, dstArrayElement, uint32_t( this->imageInfo.size() ), descriptorType, nullptr, nullptr, nullptr }
			, needsUpdate{ true }
		{
		}
		/**
		*\brief
		*	Creates a write for an array of image descriptors.
		*\param[in] dstBinding
		*	The destination binding index.
		*\param[in] dstArrayElement
		*	The first array element to update.
		*\param[in] descriptorType
		*	The descriptors type.
		*\param[in] imageInfos
		*	The image descriptors infos.
		*/
		WriteDescriptorSet( uint32_t dstBinding
			, uint32_t dstArrayElement
			, VkDescriptorType descriptorType
			, VkDescriptorImageInfoArray imageInfos )
			: imageInfo{ std::move( imageInfos ) }
			, vk{ VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, nullptr, VkDescriptorSet{}, dstBinding, dstArrayElement, uint32_t( this->imageInfo.size() ), descriptorType, nullptr, nullptr, nullptr }
			, needsUpdate{ true }
		{
		}
		/**
		*\brief
		*	Creates a write pointing to externally owned infos.
		*\remarks
		*	The infos are not copied, and update() won't modify the write.
		*\param[in] set
		*	The destination descriptor set.
		*\param[in] dstBinding
		*	The destination binding index.
		*\param[in] dstArrayElement
		*	The first array element to update.
		*\param[in] descriptorCount
		*	The number of descriptors to update.
		*\param[in] descriptorType
		*	The descriptors type.
		*\param[in] imageInfo
		*	The image descriptors infos, if any.
		*\param[in] bufferInfo
		*	The buffer descriptors infos, if any.
		*\param[in] texelBufferView
		*	The texel buffer views, if any.
		*/
		WriteDescriptorSet( VkDescriptorSet set
			, uint32_t dstBinding
			, uint32_t dstArrayElement
			, uint32_t descriptorCount
			, VkDescriptorType descriptorType
			, VkDescriptorImageInfo const * pimageInfo
			, VkDescriptorBufferInfo const * pbufferInfo
			, VkBufferView const * ptexelBufferView )
			: vk{ VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, nullptr, set, dstBinding, dstArrayElement, descriptorCount, descriptorType, pimageInfo, pbufferInfo, ptexelBufferView }
			, needsUpdate{ false }
		{
		}
		/**
		*\brief
		*	Updates the destination set, and the infos pointers, of the wrapped VkWriteDescriptorSet.
		*\remarks
		*	Does nothing if the write was created with externally owned infos.
		*\param[in] descriptorSet
		*	The destination descriptor set.
		*/
		void update( VkDescriptorSet descriptorSet )const noexcept
		{
			if ( needsUpdate )
			{
				vk.dstSet = descriptorSet;
				vk.pImageInfo = imageInfo.data();
				vk.pBufferInfo = bufferInfo.data();
				vk.pTexelBufferView = texelBufferView.data();
			}
		}
		/**
		*\return
		*	The wrapped VkWriteDescriptorSet.
		*/
		explicit operator VkWriteDescriptorSet const & ()const noexcept
		{
			return vk;
		}
		/**
		*\return
		*	A pointer to the wrapped VkWriteDescriptorSet.
		*/
		VkWriteDescriptorSet const * operator->()const noexcept
		{
			return &vk;
		}
		/**
		*\return
		*	A pointer to the wrapped VkWriteDescriptorSet.
		*/
		VkWriteDescriptorSet * operator->()noexcept
		{
			return &vk;
		}

		/**
		*\brief
		*	The image descriptors infos.
		*/
		VkDescriptorImageInfoArray imageInfo;
		/**
		*\brief
		*	The buffer descriptors infos.
		*/
		VkDescriptorBufferInfoArray bufferInfo;
		/**
		*\brief
		*	The buffer ranges of the texel buffer views (not referenced by the VkWriteDescriptorSet).
		*/
		VkDescriptorBufferInfoArray bufferViewInfo;
		/**
		*\brief
		*	The texel buffer views.
		*/
		VkBufferViewArray texelBufferView;

	private:
		mutable VkWriteDescriptorSet vk;
		bool needsUpdate;
	};
}
