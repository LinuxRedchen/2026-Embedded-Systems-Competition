#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"

class ControlNode : public rclcpp::Node
{
public:
    ControlNode() : Node("control_node")
    {
        pub_ = create_publisher<geometry_msgs::msg::Twist>("/cmd_vel", 10);

        timer_ = create_wall_timer(
            std::chrono::milliseconds(100),
            std::bind(&ControlNode::loop, this));
    }

    void loop()
    {
        geometry_msgs::msg::Twist msg;

        msg.linear.x = 0.3;
        msg.linear.y = 0.0;
        msg.angular.z = 0.1;

        pub_->publish(msg);
    }

private:
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr pub_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<ControlNode>());
    rclcpp::shutdown();
}