#pragma once

#include <string>
#include <vector>
#include "animation_frame.h"

/**
 * @brief The namespace for animation utilities
 */
namespace retronomicon::animation{
	/**
	 * @brief A class that represent an animation AnimationClip.
	 * each frame will be represented by an instance of Frame class.
	 */
    class AnimationClip {
	    public:
		    /***************************** Constructor *****************************/

	    	/**
	    	 * @brief the constructor
	    	 * 
	    	 * @param frames the std::vector respresentation of the frames
	    	 * @param name the name of of this animation
	    	 * @param repeat set true if this animation is repeated
	    	 * @param hold set true to stay on the last frame instead of going back to the default clip
	    	 */
    		AnimationClip(const std::vector<AnimationFrame>& frames, const std::string& name,bool repeat, bool hold = false) noexcept;

		    /***************************** Destructor *****************************/

	    	// ~AnimationClip(); // using default destructor

	    	/***************************** Setter *****************************/

	    	/**
	    	 * @brief set current frame number
	    	 * 
	    	 * @param frame the new frame index
	    	 */
	        void setCurrentFrame(int frame) noexcept { m_currentFrame = frame; }

	    	/**
	    	 * @brief set this clip to repeat or not
	    	 * 
	    	 * @param repeat boolean true = repeat, false = one time
	    	 */
	        void setRepeat(bool repeat) noexcept { m_repeat = repeat;} 

	    	/**
	    	 * @brief set what an AnimationComponent does when this clip is over and none is queued.
	    	 * 
	    	 * @param hold true = this clip stays current and its last frame is drawn, false = the default clip follows
	    	 */
	        void setHold(bool hold) noexcept { m_hold = hold;}

	    	/***************************** Getter *****************************/

			/**
	    	 * @brief getter of the name of this AnimationClip
	    	 * 
	    	 * @return name of the AnimationClip
	    	 */    
	        [[nodiscard]] const std::string& getName() const noexcept{ return m_name; }

			/**
	    	 * @brief getter of the current frame index
	    	 * 
	    	 * @return the current frame index, or the number of frames once the clip is finished
	    	 */    
	        [[nodiscard]] size_t getCurrentFrameIndex() const noexcept{ return static_cast<size_t>(m_currentFrame); }

			/**
	    	 * @brief getter of the current frame. A finished clip returns its last one.
	    	 * 
	    	 * @return the current frame in AnimationFrame class
	    	 */    
	        [[nodiscard]] const AnimationFrame& getCurrentFrame() const noexcept{ return m_frames[isFinished() ? m_frames.size() - 1 : m_currentFrame]; }

			/**
	    	 * @brief get the number of frame in this clip
	    	 * 
	    	 * @return the number of frame
	    	 */    
	        [[nodiscard]] int getFrameCount() const noexcept{return static_cast<int>(m_frames.size());}

	    	/***************************** Utility *****************************/

	        /**
	    	 * @brief utility to check if it's repeating or not
	    	 * 
	    	 * @return the current frame in AnimationFrame class
	    	 */    
	        [[nodiscard]] bool isRepeating() const noexcept{ return m_repeat; }

	        /**
	    	 * @brief utility to check if it stays on its last frame
	    	 * 
	    	 * @return true if the last frame is held
	    	 */    
	        [[nodiscard]] bool isHolding() const noexcept{ return m_hold; }

	    	/**
	    	 * @brief a method to check if the animation is finished?
	    	 * 
	    	 * @return true if m_repeat is false, and is currently on the last frame
	    	 */    
            [[nodiscard]] bool isFinished() const noexcept;

	    	/***************************** Operator Overload *****************************/

            /**
             * @brief overloading operator << to call to_string()
             */
            friend std::ostream& operator<<(std::ostream& os, const AnimationClip& obj) {
                return os << obj.to_string();
            }

	    	/***************************** To String *****************************/

	    	/**
	    	 * @brief a method to help people debug this object
	    	 * 
	    	 * @return Brief summary of this object in string
	    	 */
	    	[[nodiscard]] std::string to_string() const noexcept;

		    /***************************** Main Methods *****************************/

	    	/**
	    	 * @brief update the frame to the next one
	    	 * 
	    	 * @return left over delta time
	    	 */
            float update(float dt);

            /**
             * @brief go back to the start of the first frame, also after the clip has finished
             */
            void restart() noexcept;

	    private:
            /***************************** Attribute *****************************/
	    	std::vector<AnimationFrame> m_frames;
	    	std::string m_name;
	    	bool m_repeat		= false;
	    	bool m_hold			= false;
	    	int m_currentFrame	= 0;
    };
} // namespace Retronomicon